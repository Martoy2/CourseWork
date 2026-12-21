#include <exception>
#include <filesystem>
#include <iostream>
#include <string>

#include <sodium.h>

#include "builder.h"
#include "keys.h"

static int KeyGen(const std::filesystem::path& file) {
    auto public_key = sign_tool::CreateKey(file);

    std::cout << "private key: " << file.string() << " (never publish it)" << std::endl;
    std::cout << "public key: " << public_key << std::endl;

    return 0;
}

static int Build(const std::filesystem::path& json, const std::filesystem::path& db, const std::filesystem::path& key_file) {
    auto key = sign_tool::LoadKey(key_file);
    auto source = sign_tool::LoadSource(json);

    // старая подпись к новой базе не подойдёт
    std::filesystem::remove(db.string() + ".sig");

    sign_tool::BuildDatabase(source, db);
    sign_tool::SignFile(db, key);

    std::cout << "version: " << source.metadata.version << std::endl;
    std::cout << "hashes: " << source.hashes.size() << std::endl;
    std::cout << "patterns: " << source.patterns.size() << std::endl;
    std::cout << "signed: " << db.string() << ".sig" << std::endl;

    return 0;
}

int main(int argc, char* argv[]) {
    try {
        if (sodium_init() < 0)
            throw std::runtime_error("failed to init libsodium");

        auto command = argc > 1 ? std::string(argv[1]) : std::string{};

        if (command == "keygen" && argc == 3)
            return KeyGen(argv[2]);

        if (command == "build" && argc == 5)
            return Build(argv[2], argv[3], argv[4]);
    }
    catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << std::endl;
        return 1;
    }

    std::cerr << "usage:" << std::endl;
    std::cerr << "  sign-tool keygen <key>" << std::endl;
    std::cerr << "  sign-tool build <json> <db> <key>" << std::endl;

    return 1;
}
