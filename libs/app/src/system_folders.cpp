#include "system_folders.h"

#include <string>
#include <system_error>

namespace app {
#ifdef _WIN32
    std::vector<std::filesystem::path> SystemFolders() {
        auto disks = std::vector<std::filesystem::path>{};

        for (auto letter = 'A'; letter <= 'Z'; ++letter) {
            auto disk = std::filesystem::path(std::string(1, letter) + ":\\");
            std::error_code error;

            if (std::filesystem::exists(disk, error))
                disks.push_back(disk);
        }

        return disks;
    }

    std::vector<std::filesystem::path> SystemExclusions() {
        return {};
    }
#else
    std::vector<std::filesystem::path> SystemFolders() {
        return {"/"};
    }

    std::vector<std::filesystem::path> SystemExclusions() {
#ifdef __APPLE__
        // системный раздел защищён от записи, а в /Volumes лежат внешние диски
        return {"/System", "/Volumes", "/dev"};
#else
        return {"/proc", "/sys", "/dev"};
#endif
    }
#endif
}
