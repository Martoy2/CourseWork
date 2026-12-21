#ifndef COURSEWORK_SCAN_KIND_H
#define COURSEWORK_SCAN_KIND_H
#include <cstdint>

namespace database {
    enum class ScanKind : std::int32_t {
        Full = 0,
        Folder = 1
    };
}

#endif //COURSEWORK_SCAN_KIND_H
