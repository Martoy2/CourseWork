#include "engine/file.h"

#include <fstream>
#include <stdexcept>

namespace engine {
    std::vector<std::uint8_t> ReadFile(const std::filesystem::path& file) {
        auto size = std::filesystem::file_size(file);
        auto data = std::vector<std::uint8_t>(size);

        std::ifstream stream(file, std::ios::binary);

        if (!stream.read(reinterpret_cast<char*>(data.data()), static_cast<std::streamsize>(size)))
            throw std::runtime_error("Не удалось прочитать файл: " + file.string());

        return data;
    }
}
