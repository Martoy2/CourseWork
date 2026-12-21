#ifndef COURSEWORK_SIGN_TOOL_KEYS_H
#define COURSEWORK_SIGN_TOOL_KEYS_H
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

namespace sign_tool {
    std::string CreateKey(const std::filesystem::path& file);
    std::vector<std::uint8_t> LoadKey(const std::filesystem::path& file);

    void SignFile(const std::filesystem::path& file, const std::vector<std::uint8_t>& key);
}

#endif //COURSEWORK_SIGN_TOOL_KEYS_H
