#ifndef COURSEWORK_THREAT_STATE_H
#define COURSEWORK_THREAT_STATE_H
#include <cstdint>

namespace database {
    enum class ThreatState : std::int32_t {
        Active = 0,
        Quarantined = 1,
        Ignored = 2
    };
}

#endif //COURSEWORK_THREAT_STATE_H
