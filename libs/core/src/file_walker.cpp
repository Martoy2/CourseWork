#include "core/file_walker.h"

#include <algorithm>
#include <system_error>

#ifdef __APPLE__
#include <sys/stat.h>
#elif defined(_WIN32)
#include <windows.h>
#endif

namespace core {
    // проверяем что файл не в облкае (icloud/onedrive)
    static bool IsCloudOnly(const std::filesystem::path& path) {
#ifdef __APPLE__
        struct stat info{};
        return lstat(path.c_str(), &info) == 0 && (info.st_flags & SF_DATALESS);
#elif defined(_WIN32)
        auto attributes = GetFileAttributesW(path.c_str());
        return attributes != INVALID_FILE_ATTRIBUTES && (attributes & FILE_ATTRIBUTE_RECALL_ON_DATA_ACCESS);
#else
        (void)path;
        return false;
#endif
    }

    static std::filesystem::path Normalize(const std::filesystem::path& path) {
        std::error_code error;
        auto normalized = std::filesystem::canonical(path, error);

        return error ? path : normalized;
    }

    FileWalker::FileWalker(const ScanOptions& options)
        : max_file_size_(options.max_file_size) {
        for (const auto& folder : options.folders)
            folders_.push_back(Normalize(folder));

        for (const auto& exclusion : options.exclusions)
            exclusions_.push_back(Normalize(exclusion));
    }

    std::optional<std::filesystem::path> FileWalker::Next() {
        while (true) {
            std::error_code error;

            if (entries_ == std::filesystem::directory_iterator{}) {
                if (folders_.empty())
                    return std::nullopt;

                auto folder = folders_.back();
                folders_.pop_back();

                entries_ = std::filesystem::directory_iterator(folder, error);

                if (error)
                    ++skipped_;

                continue;
            }

            auto path = entries_->path();
            entries_.increment(error);

            if (error) {
                ++skipped_;
                error.clear();
            }

            if (IsExcluded(path))
                continue;

            auto type = std::filesystem::symlink_status(path, error).type();
            auto is_folder = type == std::filesystem::file_type::directory;

            if (!error && !is_folder && type != std::filesystem::file_type::regular)
                continue;

            if (error || IsCloudOnly(path)) {
                ++skipped_;
                continue;
            }

            if (is_folder) {
                folders_.push_back(path);
                continue;
            }

            if (std::filesystem::file_size(path, error) > max_file_size_ || error) {
                ++skipped_;
                continue;
            }

            return path;
        }
    }

    bool FileWalker::IsExcluded(const std::filesystem::path& path) const {
        return std::find(exclusions_.begin(), exclusions_.end(), path) != exclusions_.end();
    }
}
