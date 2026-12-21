#include "engine/sha256.h"

#include <stdexcept>

#include <sodium.h>

namespace engine {
    std::string Sha256(const std::vector<std::uint8_t>& data) {
        if (sodium_init() < 0)
            throw std::runtime_error("failed to init libsodium");

        unsigned char hash[crypto_hash_sha256_BYTES];
        crypto_hash_sha256(hash, data.data(), data.size());

        char hex[crypto_hash_sha256_BYTES * 2 + 1];
        sodium_bin2hex(hex, sizeof(hex), hash, sizeof(hash));

        return hex;
    }
}
