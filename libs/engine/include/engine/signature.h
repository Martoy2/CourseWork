#ifndef COURSEWORK_ENGINE_SIGNATURE_H
#define COURSEWORK_ENGINE_SIGNATURE_H
#include <cstdint>
#include <string>
#include <vector>

namespace engine {
    struct Signature {
        std::string name;
        std::vector<std::uint8_t> bytes;
        std::vector<std::uint8_t> mask; // 1 = байт должен совпасть, 0 = ??
    };
}

#endif //COURSEWORK_ENGINE_SIGNATURE_H
