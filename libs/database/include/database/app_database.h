#ifndef COURSEWORK_APP_DATABASE_H
#define COURSEWORK_APP_DATABASE_H
#include <filesystem>
#include <memory>

namespace database {
    class AppDatabase {
    public:
        explicit AppDatabase(const std::filesystem::path& file);
        ~AppDatabase();

        AppDatabase(const AppDatabase&) = delete;
        AppDatabase& operator=(const AppDatabase&) = delete;

        struct Impl;
        Impl& GetImpl() noexcept { return *impl_; }

    private:
        std::unique_ptr<Impl> impl_;
    };
}

#endif //COURSEWORK_APP_DATABASE_H
