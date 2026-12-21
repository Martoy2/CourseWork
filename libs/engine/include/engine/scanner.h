#ifndef COURSEWORK_ENGINE_SCANNER_H
#define COURSEWORK_ENGINE_SCANNER_H
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "engine/signature.h"

namespace engine {
    struct Match {
        std::string name;
        std::size_t offset = 0;
    };

    class Scanner {
    public:
        bool AddSignature(const std::string& name, const std::string& pattern);

        std::optional<Match> ScanBuffer(const std::vector<std::uint8_t>& data) const;
        std::optional<Match> ScanFile(const std::filesystem::path& file) const;

    private:
        std::vector<Signature> signatures_;
    };
}

#endif //COURSEWORK_ENGINE_SCANNER_H
