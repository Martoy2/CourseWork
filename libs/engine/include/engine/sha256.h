#ifndef COURSEWORK_ENGINE_SHA256_H
#define COURSEWORK_ENGINE_SHA256_H
#include <cstdint>
#include <string>
#include <vector>

namespace engine {
    std::string Sha256(const std::vector<std::uint8_t>& data);
}

#endif //COURSEWORK_ENGINE_SHA256_H
