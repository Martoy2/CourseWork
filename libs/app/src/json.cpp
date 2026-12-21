#include "json.h"

namespace app {
    static std::string KindName(database::ScanKind kind) {
        return kind == database::ScanKind::Full ? "full" : "folder";
    }

    static std::string StatusName(database::ScanStatus status) {
        switch (status) {
            case database::ScanStatus::Completed: return "completed";
            case database::ScanStatus::Stopped: return "stopped";
            case database::ScanStatus::Failed: return "failed";
        }

        return "failed";
    }

    static std::string StateName(database::ThreatState state) {
        switch (state) {
            case database::ThreatState::Active: return "active";
            case database::ThreatState::Quarantined: return "quarantined";
            case database::ThreatState::Ignored: return "ignored";
        }

        return "active";
    }

    static std::string MethodName(bool by_hash) {
        return by_hash ? "hash" : "pattern";
    }

    nlohmann::json ToJson(const core::DatabaseInfo& info) {
        return {
            {"version", info.version},
            {"createdAt", info.created_at},
            {"hashCount", info.hashes},
            {"patternCount", info.patterns}
        };
    }

    nlohmann::json ToJson(const database::ThreatEntity& threat) {
        auto json = nlohmann::json{
            {"id", threat.id},
            {"name", threat.name},
            {"path", threat.path},
            {"sha256", threat.sha256},
            {"level", threat.risk},
            {"method", MethodName(threat.by_hash)},
            {"offset", nullptr},
            {"size", threat.size},
            {"state", StateName(threat.GetState())}
        };

        if (!threat.by_hash)
            json["offset"] = threat.offset;

        return json;
    }

    nlohmann::json ToJson(const database::ScanEntity& scan, const std::vector<database::ThreatEntity>& threats) {
        auto json = nlohmann::json{
            {"id", scan.id},
            {"kind", KindName(scan.GetKind())},
            {"target", nullptr},
            {"status", StatusName(scan.GetStatus())},
            {"startedAt", scan.started_at},
            {"finishedAt", scan.finished_at},
            {"filesScanned", scan.checked},
            {"filesSkipped", scan.skipped},
            {"databaseVersion", scan.db_version},
            {"threats", nlohmann::json::array()}
        };

        if (scan.GetKind() == database::ScanKind::Folder)
            json["target"] = scan.path;

        for (const auto& threat : threats)
            json["threats"].push_back(ToJson(threat));

        return json;
    }

    nlohmann::json ToJson(const database::QuarantineEntity& item) {
        return {
            {"id", item.id},
            {"name", item.name},
            {"originalPath", item.path},
            {"sha256", item.sha256},
            {"level", item.risk},
            {"method", MethodName(item.by_hash)},
            {"size", item.size},
            {"quarantinedAt", item.added_at}
        };
    }

    nlohmann::json ToJson(const database::SettingsEntity& settings, const std::vector<std::string>& exclusions) {
        return {
            {"theme", settings.theme},
            {"maxFileSizeMb", settings.max_file_size_mb},
            {"exclusions", exclusions}
        };
    }

    std::string Dump(const nlohmann::json& json) {
        // имя файла может быть не в UTF-8, но кидать ошибку нельзя
        return json.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace);
    }
}
