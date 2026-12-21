#include "database/app_database.h"

#include "app_schema.h"

namespace database {
    AppDatabase::AppDatabase(const std::filesystem::path& file)
        : impl_(std::make_unique<Impl>(Impl{schema::MakeAppStorage(file.string())})) {
        if (file.has_parent_path())
            std::filesystem::create_directories(file.parent_path());

        impl_->storage.open_forever();
        impl_->storage.sync_schema(true); // true — не терять данные при смене схемы
    }

    AppDatabase::~AppDatabase() = default;
}
