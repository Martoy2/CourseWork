#include "app/scan_task.h"

#include <ctime>
#include <exception>
#include <functional>
#include <vector>

#include "json.h"

namespace app {
    static database::ThreatEntity ToEntity(const core::Threat& threat, std::int64_t scan_id) {
        auto entity = database::ThreatEntity{};
        entity.scan_id = scan_id;
        entity.path = threat.file.string();
        entity.name = threat.name;
        entity.sha256 = threat.sha256;
        entity.SetRisk(threat.risk);
        entity.by_hash = threat.by_hash;
        entity.offset = static_cast<std::int64_t>(threat.offset);
        entity.size = static_cast<std::int64_t>(threat.size);

        return entity;
    }

    ScanTask::ScanTask(Window& window, database::ScanRepository& scans)
        : window_(window), scans_(scans) {
    }

    ScanTask::~ScanTask() {
        stop_ = true;

        if (thread_.joinable())
            thread_.join();

        if (running_)
            Finish();
    }

    void ScanTask::Start(core::Core& core, const core::ScanOptions& options, const database::ScanEntity& scan) {
        if (thread_.joinable())
            thread_.join();

        scan_ = scan;
        scan_.started_at = std::time(nullptr);
        scan_.finished_at = scan_.started_at;
        scan_.id = scans_.Add(scan_);

        result_ = {};
        saved_threats_ = 0;
        last_progress_ = {};
        stop_ = false;
        failed_ = false;
        running_ = true;

        thread_ = std::thread(&ScanTask::Work, this, std::ref(core), options);
    }

    void ScanTask::Stop() {
        stop_ = true;
    }

    void ScanTask::Work(core::Core& core, const core::ScanOptions& options) {
        try {
            result_ = core.Scan(options, *this);
        }
        catch (const std::exception&) {
            failed_ = true;
        }

        window_.Post([this] { Finish(); });
    }

    void ScanTask::OnCount(const std::filesystem::path& file) {
        SendProgress({
            {"phase", "counting"},
            {"scanned", 0},
            {"total", nullptr},
            {"currentPath", file.string()}
        });
    }

    void ScanTask::OnFile(const std::filesystem::path& file, std::size_t done, std::size_t total) {
        if (done == 1 || done == total)
            last_progress_ = {};

        SendProgress({
            {"phase", "scanning"},
            {"scanned", done},
            {"total", total},
            {"currentPath", file.string()}
        });
    }

    void ScanTask::OnThreat(const core::Threat& threat) {
        window_.Post([this, threat] { SaveThreat(threat); });
    }

    bool ScanTask::IsStopped() {
        return stop_;
    }

    void ScanTask::SendProgress(const Json& progress) {
        auto now = std::chrono::steady_clock::now();

        if (now - last_progress_ < std::chrono::milliseconds(80))
            return;

        last_progress_ = now;
        window_.Post([this, progress] { window_.Emit("scanProgress", progress); });
    }

    void ScanTask::SaveThreat(const core::Threat& threat) {
        auto entity = ToEntity(threat, scan_.id);
        ++saved_threats_;

        try {
            entity.id = scans_.AddThreat(entity);
        }
        catch (const std::exception&) {
            failed_ = true;
            return;
        }

        window_.Emit("threatFound", ToJson(entity));
    }

    void ScanTask::Finish() {
        while (saved_threats_ < result_.threats.size())
            SaveThreat(result_.threats[saved_threats_]);

        running_ = false;

        scan_.checked = static_cast<std::int64_t>(result_.checked);
        scan_.skipped = static_cast<std::int64_t>(result_.skipped);
        scan_.finished_at = std::time(nullptr);

        if (failed_)
            scan_.SetStatus(database::ScanStatus::Failed);
        else
            scan_.SetStatus(result_.stopped ? database::ScanStatus::Stopped : database::ScanStatus::Completed);

        auto threats = std::vector<database::ThreatEntity>{};

        try {
            scans_.Update(scan_);
            threats = scans_.GetThreats(scan_.id);
        }
        catch (const std::exception&) {
            scan_.SetStatus(database::ScanStatus::Failed);
        }

        window_.Emit("scanFinished", ToJson(scan_, threats));
    }
}
