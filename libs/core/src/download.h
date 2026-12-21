#ifndef COURSEWORK_CORE_DOWNLOAD_H
#define COURSEWORK_CORE_DOWNLOAD_H
#include <cstdint>
#include <filesystem>
#include <string>

#include "core/updater.h"

namespace core {
    void DownloadFile(const std::string& url, const std::filesystem::path& file, std::int64_t max_size, UpdateListener& listener);
}

#endif //COURSEWORK_CORE_DOWNLOAD_H
