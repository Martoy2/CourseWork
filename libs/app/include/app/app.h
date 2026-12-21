#ifndef COURSEWORK_APP_H
#define COURSEWORK_APP_H
#include <cstdint>
#include <filesystem>
#include <memory>
#include <string>
#include <vector>

#include "app/scan_task.h"
#include "app/update_task.h"
#include "app/window.h"
#include "core/core.h"
#include "core/quarantine.h"
#include "core/updater.h"
#include "database/app_database.h"
#include "database/repository/quarantine_repository.h"
#include "database/repository/scan_repository.h"
#include "database/repository/settings_repository.h"

namespace app {
    class App {
    public:
        App(const std::filesystem::path& folder, const std::string& public_key, const std::string& update_url);

        void Run();

    private:
        void BindButtons();

        void GetOverview(const std::string& call);
        void UpdateDatabase(const std::string& call);

        Json StartScan(const Json& args);
        Json StopScan(const Json& args);
        Json PickFolder(const Json& args);
        Json GetHistory(const Json& args);

        Json QuarantineThreat(const Json& args);
        Json IgnoreThreat(const Json& args);
        Json GetQuarantine(const Json& args);
        Json RestoreFile(const Json& args);
        Json DeleteFile(const Json& args);

        Json GetSettings(const Json& args);
        Json SaveSettings(const Json& args);

        void LoadCore();
        void StartUpdate();
        void FinishUpdate(bool found, std::string error);

        Json MakeOverview();
        core::ScanOptions MakeOptions();
        void SetThreatState(std::int64_t id, database::ThreatState state);

        std::filesystem::path signatures_;
        std::string public_key_;

        database::AppDatabase database_;
        database::ScanRepository scans_;
        database::QuarantineRepository items_;
        database::SettingsRepository settings_;

        core::Quarantine quarantine_;
        core::Updater updater_;
        std::unique_ptr<core::Core> core_;
        std::string core_error_;

        std::vector<std::string> overview_calls_;
        std::vector<std::string> update_calls_;

        // порядок важен: сначала останавливаются задачи, потом закрывается окно
        Window window_;
        ScanTask scan_;
        UpdateTask update_;
    };
}

#endif //COURSEWORK_APP_H
