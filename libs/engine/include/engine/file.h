#ifndef COURSEWORK_ENGINE_FILE_H
#define COURSEWORK_ENGINE_FILE_H
#include <cstdint>
#include <filesystem>
#include <vector>

namespace engine {
    std::vector<std::uint8_t> ReadFile(const std::filesystem::path& file);
}

#endif //COURSEWORK_ENGINE_FILE_H
