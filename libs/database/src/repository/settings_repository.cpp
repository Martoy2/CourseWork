#include "database/repository/settings_repository.h"

#include "app_schema.h"

namespace database {
    using namespace sqlite_orm;

    SettingsRepository::SettingsRepository(AppDatabase& database)
        : database_(database) {
    }

    SettingsEntity SettingsRepository::Get() {
        return database_.GetImpl().storage.get_optional<SettingsEntity>(1).value_or(SettingsEntity{});
    }

    std::vector<std::string> SettingsRepository::GetExclusions() {
        return database_.GetImpl().storage.select(&ExclusionEntity::path, order_by(&ExclusionEntity::id));
    }

    void SettingsRepository::Save(const SettingsEntity& settings, const std::vector<std::string>& exclusions) {
        auto& storage = database_.GetImpl().storage;
        auto transaction = storage.transaction_guard();

        storage.replace(settings);
        storage.remove_all<ExclusionEntity>();

        for (const auto& path : exclusions)
            storage.insert(ExclusionEntity{0, path});

        transaction.commit();
    }
}
