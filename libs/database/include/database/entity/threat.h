#ifndef COURSEWORK_THREAT_H
#define COURSEWORK_THREAT_H
#include <cstdint>
#include <string>

#include "database/model/danger_level.h"
#include "database/model/threat_state.h"

namespace database {
    struct ThreatEntity {
        std::int64_t id = 0;
        std::int64_t scan_id = 0;

        std::string path;
        std::string name;
        std::string sha256;

        std::int32_t risk = static_cast<std::int32_t>(DangerLevel::Medium);
        std::int32_t state = static_cast<std::int32_t>(ThreatState::Active);

        bool by_hash = false;
        std::int64_t offset = 0;
        std::int64_t size = 0;

        DangerLevel GetRisk() const { return static_cast<DangerLevel>(risk); }
        void SetRisk(DangerLevel value) { risk = static_cast<std::int32_t>(value); }

        ThreatState GetState() const { return static_cast<ThreatState>(state); }
        void SetState(ThreatState value) { state = static_cast<std::int32_t>(value); }
    };
}

#endif //COURSEWORK_THREAT_H
