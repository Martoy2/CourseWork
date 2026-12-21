#include "keys.h"

#include <fstream>
#include <stdexcept>

#include <sodium.h>

#include "engine/file.h"

namespace sign_tool {
    static std::string ToHex(const unsigned char* data, std::size_t size) {
        auto hex = std::string(size * 2 + 1, '\0');
        sodium_bin2hex(hex.data(), hex.size(), data, size);
        hex.pop_back();

        return hex;
    }

    std::string CreateKey(const std::filesystem::path& file) {
        if (std::filesystem::exists(file))
            throw std::runtime_error("key already exists: " + file.string());

        unsigned char public_key[crypto_sign_PUBLICKEYBYTES];
        unsigned char private_key[crypto_sign_SECRETKEYBYTES];
        crypto_sign_keypair(public_key, private_key);

        std::ofstream stream(file);
        std::filesystem::permissions(
            file,
            std::filesystem::perms::owner_read | std::filesystem::perms::owner_write
        );

        stream << ToHex(private_key, sizeof(private_key));
        stream.close();

        if (!stream)
            throw std::runtime_error("failed to write key: " + file.string());

        return ToHex(public_key, sizeof(public_key));
    }

    std::vector<std::uint8_t> LoadKey(const std::filesystem::path& file) {
        auto hex = engine::ReadFile(file);
        auto key = std::vector<std::uint8_t>(crypto_sign_SECRETKEYBYTES);
        std::size_t size = 0;

        auto error = sodium_hex2bin(
            key.data(), key.size(),
            reinterpret_cast<const char*>(hex.data()), hex.size(),
            "\r\n", &size, nullptr
        );

        if (error || size != key.size())
            throw std::runtime_error("bad key: " + file.string());

        return key;
    }

    void SignFile(const std::filesystem::path& file, const std::vector<std::uint8_t>& key) {
        auto data = engine::ReadFile(file);

        unsigned char signature[crypto_sign_BYTES];
        crypto_sign_detached(signature, nullptr, data.data(), data.size(), key.data());

        std::ofstream stream(file.string() + ".sig", std::ios::binary);
        stream.write(reinterpret_cast<const char*>(signature), sizeof(signature));
        stream.close();

        if (!stream)
            throw std::runtime_error("failed to write signature: " + file.string() + ".sig");
    }
}
