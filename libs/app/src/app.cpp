#include "app/app.h"

#include <exception>
#include <functional>
#include <stdexcept>
#include <utility>

#include <nfd.hpp>

#include "error_text.h"
#include "json.h"
#include "system_folders.h"

namespace app {
    App::App(const std::filesystem::path& folder, const std::string& public_key, const std::string& update_url)
        : signatures_(folder / "signatures.db"),
          public_key_(public_key),
          database_(folder / "app.db"),
          scans_(database_),
          items_(database_),
          settings_(database_),
          quarantine_(database_, folder / "quarantine"),
          updater_(signatures_, public_key, update_url),
          scan_(window_, scans_),
          update_(window_, updater_, std::bind_front(&App::FinishUpdate, this)) {
        LoadCore();
        BindButtons();
    }

    void App::Run() {
        window_.Run();
    }

    void App::BindButtons() {
        window_.BindLate("getOverview", std::bind_front(&App::GetOverview, this));
        window_.BindLate("updateDatabase", std::bind_front(&App::UpdateDatabase, this));

        window_.Bind("startScan", std::bind_front(&App::StartScan, this));
        window_.Bind("stopScan", std::bind_front(&App::StopScan, this));
        window_.Bind("pickFolder", std::bind_front(&App::PickFolder, this));
        window_.Bind("getHistory", std::bind_front(&App::GetHistory, this));

        window_.Bind("quarantineThreat", std::bind_front(&App::QuarantineThreat, this));
        window_.Bind("ignoreThreat", std::bind_front(&App::IgnoreThreat, this));
        window_.Bind("getQuarantine", std::bind_front(&App::GetQuarantine, this));
        window_.Bind("restoreFile", std::bind_front(&App::RestoreFile, this));
        window_.Bind("deleteFile", std::bind_front(&App::DeleteFile, this));

        window_.Bind("getSettings", std::bind_front(&App::GetSettings, this));
        window_.Bind("saveSettings", std::bind_front(&App::SaveSettings, this));
    }

    void App::GetOverview(const std::string& call) {
        if (core_) {
            window_.Resolve(call, MakeOverview());
            return;
        }

        // если базы ещё нет, например при первом запуске скачиваем и отвечаем потом
        overview_calls_.push_back(call);
        StartUpdate();
    }

    void App::UpdateDatabase(const std::string& call) {
        if (scan_.IsRunning())
            throw std::runtime_error("Дождитесь конца проверки");

        update_calls_.push_back(call);
        StartUpdate();
    }

    Json App::StartScan(const Json& args) {
        if (!core_)
            throw std::runtime_error(core_error_);

        if (scan_.IsRunning())
            throw std::runtime_error("Проверка уже идёт");

        if (update_.IsRunning())
            throw std::runtime_error("Дождитесь конца обновления базы");

        auto options = MakeOptions();
        auto scan = database::ScanEntity{};
        scan.db_version = core_->GetInfo().version;

        if (args.at(0) == "folder") {
            scan.SetKind(database::ScanKind::Folder);
            scan.path = args.at(1).get<std::string>();

            if (!std::filesystem::is_directory(scan.path))
                throw std::runtime_error("Папка не найдена: " + scan.path);

            options.folders = {scan.path};
        }
        else {
            options.folders = SystemFolders();

            for (const auto& path : SystemExclusions())
                options.exclusions.push_back(path);
        }

        scan_.Start(*core_, options, scan);
        return nullptr;
    }

    Json App::StopScan(const Json&) {
        scan_.Stop();
        return nullptr;
    }

    Json App::PickFolder(const Json&) {
        NFD::Guard guard;
        NFD::UniquePathU8 path;

        auto result = NFD::PickFolder(path);

        if (result == NFD_ERROR)
            throw std::runtime_error("Не удалось открыть выбор папки");

        if (result == NFD_CANCEL)
            return nullptr;

        return std::string(path.get());
    }

    Json App::GetHistory(const Json& args) {
        auto before_id = args.at(0).is_null() ? scan_.GetRunningId() : args.at(0).get<std::int64_t>();
        auto count = args.at(1).get<int>();
        auto only_threats = args.at(2).get<bool>();
        auto history = Json::array();

        for (const auto& scan : scans_.GetPage(before_id, count, only_threats))
            history.push_back(ToJson(scan, scans_.GetThreats(scan.id)));

        return history;
    }

    Json App::QuarantineThreat(const Json& args) {
        auto id = args.at(0).get<std::int64_t>();
        auto threat = scans_.GetThreat(id);

        if (!threat)
            throw std::runtime_error("Угроза не найдена");

        if (threat->GetState() == database::ThreatState::Quarantined)
            throw std::runtime_error("Файл уже в карантине");

        quarantine_.Put(*threat);
        SetThreatState(id, database::ThreatState::Quarantined);

        return nullptr;
    }

    Json App::IgnoreThreat(const Json& args) {
        SetThreatState(args.at(0).get<std::int64_t>(), database::ThreatState::Ignored);
        return nullptr;
    }

    Json App::GetQuarantine(const Json&) {
        auto items = Json::array();
        std::int64_t before_id = 0;

        while (true) {
            auto page = items_.GetPage(before_id, 200);

            if (page.empty())
                break;

            for (const auto& item : page)
                items.push_back(ToJson(item));

            before_id = page.back().id;
        }

        return items;
    }

    Json App::RestoreFile(const Json& args) {
        auto id = args.at(0).get<std::int64_t>();
        auto item = items_.Get(id);

        quarantine_.Restore(id);

        if (item)
            SetThreatState(item->threat_id, database::ThreatState::Ignored);

        return nullptr;
    }

    Json App::DeleteFile(const Json& args) {
        quarantine_.Delete(args.at(0).get<std::int64_t>());
        return nullptr;
    }

    Json App::GetSettings(const Json&) {
        return ToJson(settings_.Get(), settings_.GetExclusions());
    }

    Json App::SaveSettings(const Json& args) {
        auto settings = database::SettingsEntity{};
        settings.theme = args.at(0).at("theme").get<std::string>();
        settings.max_file_size_mb = args.at(0).at("maxFileSizeMb").get<std::int64_t>();

        if (settings.max_file_size_mb < 1)
            throw std::runtime_error("Размер файла должен быть не меньше 1 МБ");

        settings_.Save(settings, args.at(0).at("exclusions").get<std::vector<std::string>>());
        return nullptr;
    }

    void App::LoadCore() {
        core_.reset();
        core_error_.clear();

        try {
            core_ = std::make_unique<core::Core>(signatures_, public_key_);
        }
        catch (const std::exception& error) {
            core_error_ = ErrorText(error);
        }
    }

    void App::StartUpdate() {
        if (!update_.IsRunning())
            update_.Start(core_ ? core_->GetInfo().version : 0);
    }

    void App::FinishUpdate(bool found, std::string error) {
        if (found) {
            window_.Emit("updateStep", "installing");
            core_.reset(); // закрываем старую базу, чтобы заменить файл

            try {
                updater_.Install();
            }
            catch (const std::exception& install_error) {
                error = ErrorText(install_error);
            }

            LoadCore();
        }

        for (const auto& call : std::exchange(overview_calls_, {})) {
            if (core_)
                window_.Resolve(call, MakeOverview());
            else
                window_.Reject(call, core_error_ + ". " + error);
        }

        if (error.empty())
            error = core_error_;

        for (const auto& call : std::exchange(update_calls_, {})) {
            if (error.empty())
                window_.Resolve(call, {{"updated", found}, {"database", ToJson(core_->GetInfo())}});
            else
                window_.Reject(call, error);
        }
    }

    Json App::MakeOverview() {
        auto last = scans_.GetPage(scan_.GetRunningId(), 1);
        auto last_scan = Json(nullptr);

        if (!last.empty())
            last_scan = ToJson(last.front(), scans_.GetThreats(last.front().id));

        return {
            {"appVersion", "0.1.0"},
            {"database", ToJson(core_->GetInfo())},
            {"lastScan", last_scan},
            {"quarantineCount", items_.Count()}
        };
    }

    core::ScanOptions App::MakeOptions() {
        auto options = core::ScanOptions{};
        options.max_file_size = static_cast<std::uintmax_t>(settings_.Get().max_file_size_mb) * 1024 * 1024;

        for (const auto& path : settings_.GetExclusions())
            options.exclusions.push_back(path);

        return options;
    }

    void App::SetThreatState(std::int64_t id, database::ThreatState state) {
        auto threat = scans_.GetThreat(id);

        if (!threat)
            throw std::runtime_error("Угроза не найдена");

        threat->SetState(state);
        scans_.UpdateThreat(*threat);
    }
}
