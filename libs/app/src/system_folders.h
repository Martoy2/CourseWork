#ifndef COURSEWORK_APP_SYSTEM_FOLDERS_H
#define COURSEWORK_APP_SYSTEM_FOLDERS_H
#include <filesystem>
#include <vector>

namespace app {
    std::vector<std::filesystem::path> SystemFolders();
    std::vector<std::filesystem::path> SystemExclusions();
}

#endif //COURSEWORK_APP_SYSTEM_FOLDERS_H
