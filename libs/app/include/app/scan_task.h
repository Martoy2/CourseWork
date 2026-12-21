#ifndef COURSEWORK_APP_SCAN_TASK_H
#define COURSEWORK_APP_SCAN_TASK_H
#include <atomic>
#include <chrono>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <thread>

#include "app/window.h"
#include "core/core.h"
#include "database/entity/scan.h"
#include "database/repository/scan_repository.h"

namespace app {
    class ScanTask : private core::ScanListener {
    public:
        ScanTask(Window& window, database::ScanRepository& scans);
        ~ScanTask() override;

        void Start(core::Core& core, const core::ScanOptions& options, const database::ScanEntity& scan);
        void Stop();

        bool IsRunning() const { return running_; }

        std::int64_t GetRunningId() const { return running_ ? scan_.id : 0; }

    private:
        void Work(core::Core& core, const core::ScanOptions& options);
        void OnCount(const std::filesystem::path& file) override;
        void OnFile(const std::filesystem::path& file, std::size_t done, std::size_t total) override;
        void OnThreat(const core::Threat& threat) override;
        bool IsStopped() override;
        void SendProgress(const Json& progress);

        // из главного потока, с базой работает только он
        void SaveThreat(const core::Threat& threat);
        void Finish();

        Window& window_;
        database::ScanRepository& scans_;

        database::ScanEntity scan_;
        core::ScanResult result_;
        std::size_t saved_threats_ = 0;
        bool running_ = false;

        std::thread thread_;
        std::atomic<bool> stop_ = false;
        std::atomic<bool> failed_ = false;
        std::chrono::steady_clock::time_point last_progress_;
    };
}

#endif //COURSEWORK_APP_SCAN_TASK_H
