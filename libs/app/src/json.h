#ifndef COURSEWORK_APP_JSON_H
#define COURSEWORK_APP_JSON_H
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include "core/core.h"
#include "database/entity/quarantine.h"
#include "database/entity/scan.h"
#include "database/entity/settings.h"
#include "database/entity/threat.h"

// имена полей совпадают с src/api/types.ts в интерфейсе
namespace app {
    nlohmann::json ToJson(const core::DatabaseInfo& info);
    nlohmann::json ToJson(const database::ThreatEntity& threat);
    nlohmann::json ToJson(const database::ScanEntity& scan, const std::vector<database::ThreatEntity>& threats);
    nlohmann::json ToJson(const database::QuarantineEntity& item);
    nlohmann::json ToJson(const database::SettingsEntity& settings, const std::vector<std::string>& exclusions);

    std::string Dump(const nlohmann::json& json);
}

#endif //COURSEWORK_APP_JSON_H
