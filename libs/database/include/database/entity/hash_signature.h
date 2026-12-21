#ifndef COURSEWORK_HASH_SIGNATURE_H
#define COURSEWORK_HASH_SIGNATURE_H
#include <cstdint>
#include <string>

#include "database/model/danger_level.h"

namespace database {
    struct HashSignatureEntity {
        std::int64_t id = 0;

        std::string sha256;
        std::string name;

        std::int32_t risk = static_cast<std::int32_t>(DangerLevel::Medium);

        std::int64_t added_at = 0;

        DangerLevel GetRisk() const { return static_cast<DangerLevel>(risk); }
        void SetRisk(DangerLevel value) { risk = static_cast<std::int32_t>(value); }
    };
}

#endif //COURSEWORK_HASH_SIGNATURE_H
