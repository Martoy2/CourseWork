#ifndef COURSEWORK_ENGINE_PATTERN_H
#define COURSEWORK_ENGINE_PATTERN_H
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "engine/signature.h"

namespace engine {
    std::optional<Signature> ParseSignature(const std::string& name, const std::string& pattern);
    std::optional<std::size_t> FindPattern(const std::vector<std::uint8_t>& data, const Signature& signature);
}

#endif //COURSEWORK_ENGINE_PATTERN_H
