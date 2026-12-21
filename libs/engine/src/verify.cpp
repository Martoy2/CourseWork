#include "engine/verify.h"

#include <stdexcept>

#include <sodium.h>

#include "engine/file.h"

namespace engine {
    bool VerifyFile(const std::filesystem::path& file, const std::string& public_key) {
        if (sodium_init() < 0)
            throw std::runtime_error("failed to init libsodium");

        unsigned char key[crypto_sign_PUBLICKEYBYTES];
        std::size_t size = 0;

        auto error = sodium_hex2bin(
            key, sizeof(key),
            public_key.data(), public_key.size(),
            nullptr, &size, nullptr
        );

        if (error || size != sizeof(key))
            throw std::runtime_error("Неверный публичный ключ базы сигнатур");

        auto data = ReadFile(file);
        auto signature = ReadFile(file.string() + ".sig");

        if (signature.size() != crypto_sign_BYTES)
            return false;

        return crypto_sign_verify_detached(signature.data(), data.data(), data.size(), key) == 0;
    }
}
