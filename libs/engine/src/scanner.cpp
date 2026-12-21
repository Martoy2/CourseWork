#include "engine/scanner.h"

#include "engine/file.h"
#include "engine/pattern.h"

namespace engine {
    bool Scanner::AddSignature(const std::string& name, const std::string& pattern) {
        auto signature = ParseSignature(name, pattern);

        if (!signature)
            return false;

        signatures_.push_back(*signature);
        return true;
    }

    std::optional<Match> Scanner::ScanBuffer(const std::vector<std::uint8_t>& data) const {
        for (const auto& signature : signatures_) {
            auto offset = FindPattern(data, signature);

            if (offset)
                return Match{signature.name, *offset};
        }

        return std::nullopt;
    }

    std::optional<Match> Scanner::ScanFile(const std::filesystem::path& file) const {
        return ScanBuffer(ReadFile(file));
    }
}
