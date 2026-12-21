#include <cstdlib>
#include <exception>
#include <filesystem>
#include <iostream>
#include <stdexcept>
#include <string>

#include "app/app.h"

// публичный ключ
static const std::string kPublicKey = "b37b186e564195b5beffd6b672a01ae4c494ca23d7229597c6871b3f1b74a5f6";

static const std::string kUpdateUrl = "https://github.com/Martoy2/CourseWork/releases/download/signatures/signatures.db";

static std::filesystem::path DataFolder() {
#ifdef _WIN32
    auto home = std::getenv("LOCALAPPDATA");
    auto folder = "DLYB";
#elif defined(__APPLE__)
    auto home = std::getenv("HOME");
    auto folder = "Library/Application Support/DLYB";
#else
    auto home = std::getenv("HOME");
    auto folder = ".local/share/DLYB";
#endif

    if (!home)
        throw std::runtime_error("не найдена папка пользователя");

    return std::filesystem::path(home) / folder;
}

int main() {
    try {
        app::App(DataFolder(), kPublicKey, kUpdateUrl).Run();
    }
    catch (const std::exception& error) {
        std::cerr << "error: " << error.what() << std::endl;
        return 1;
    }

    return 0;
}
