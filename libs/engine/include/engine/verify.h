#ifndef COURSEWORK_ENGINE_VERIFY_H
#define COURSEWORK_ENGINE_VERIFY_H
#include <filesystem>
#include <string>

namespace engine {
    bool VerifyFile(const std::filesystem::path& file, const std::string& public_key);
}

#endif //COURSEWORK_ENGINE_VERIFY_H
