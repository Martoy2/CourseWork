#ifndef COURSEWORK_SCAN_STATUS_H
#define COURSEWORK_SCAN_STATUS_H
#include <cstdint>

namespace database {
    enum class ScanStatus : std::int32_t {
        Completed = 0,
        Stopped = 1,
        Failed = 2
    };
}

#endif //COURSEWORK_SCAN_STATUS_H
