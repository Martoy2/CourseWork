#ifndef COURSEWORK_CORE_FILE_WALKER_H
#define COURSEWORK_CORE_FILE_WALKER_H
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <vector>

namespace core {
    struct ScanOptions {
        std::vector<std::filesystem::path> folders;
        std::vector<std::filesystem::path> exclusions;

        std::uintmax_t max_file_size = 64 * 1024 * 1024;
    };

    class FileWalker {
    public:
        explicit FileWalker(const ScanOptions& options);

        std::optional<std::filesystem::path> Next();
        std::size_t GetSkipped() const { return skipped_; }

    private:
        bool IsExcluded(const std::filesystem::path& path) const;

        std::vector<std::filesystem::path> folders_;
        std::vector<std::filesystem::path> exclusions_;
        std::uintmax_t max_file_size_;

        std::filesystem::directory_iterator entries_;
        std::size_t skipped_ = 0;
    };
}

#endif //COURSEWORK_CORE_FILE_WALKER_H
