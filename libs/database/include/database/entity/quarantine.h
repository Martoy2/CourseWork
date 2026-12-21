#ifndef COURSEWORK_QUARANTINE_ENTITY_H
#define COURSEWORK_QUARANTINE_ENTITY_H
#include <cstdint>
#include <string>

#include "database/model/danger_level.h"

namespace database {
    struct QuarantineEntity {
        std::int64_t id = 0;
        std::int64_t threat_id = 0;

        std::string path;
        std::string stored_name;

        std::string name;
        std::string sha256;

        std::int32_t risk = static_cast<std::int32_t>(DangerLevel::Medium);
        bool by_hash = false;

        std::int64_t size = 0;
        std::int32_t permissions = 0;

        std::int64_t added_at = 0;

        DangerLevel GetRisk() const { return static_cast<DangerLevel>(risk); }
        void SetRisk(DangerLevel value) { risk = static_cast<std::int32_t>(value); }
    };
}

#endif //COURSEWORK_QUARANTINE_ENTITY_H
