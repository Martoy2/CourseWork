#include "engine/pattern.h"

#include <cstdlib>
#include <optional>

namespace engine {
    std::optional<Signature> ParseSignature(const std::string& name, const std::string& pattern) {
        auto bytes = std::vector<std::uint8_t>{};
        auto mask = std::vector<std::uint8_t>{};
        auto has_byte = false;

        auto current = pattern.c_str();
        auto end = current + pattern.size();

        while (current < end) {
            if (*current == ' ') {
                ++current;
            }
            else if (*current == '?') {
                ++current;

                if (*current == '?')
                    ++current;

                bytes.push_back(0);
                mask.push_back(0);
            }
            else {
                char* next = nullptr;
                auto value = std::strtoul(current, &next, 16);

                if (next == current || value > 0xFF)
                    return std::nullopt;

                bytes.push_back(static_cast<std::uint8_t>(value));
                mask.push_back(1);
                has_byte = true;
                current = next;
            }
        }

        if (!has_byte)
            return std::nullopt;

        return Signature{name, bytes, mask};
    }

    std::optional<std::size_t> FindPattern(const std::vector<std::uint8_t>& data, const Signature& signature) {
        auto s = signature.bytes.size();
        auto d = signature.bytes.data();
        auto m = signature.mask.data();

        if (data.size() < s)
            return std::nullopt;

        for (std::size_t i = 0; i <= data.size() - s; ++i) {
            bool found = true;

            for (std::size_t j = 0; j < s; ++j) {
                if (data[i + j] != d[j] && m[j]) {
                    found = false;
                    break;
                }
            }

            if (found)
                return i;
        }

        return std::nullopt;
    }
}
