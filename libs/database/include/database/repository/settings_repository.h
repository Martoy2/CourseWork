#ifndef COURSEWORK_SETTINGS_REPOSITORY_H
#define COURSEWORK_SETTINGS_REPOSITORY_H
#include <string>
#include <vector>

#include "database/app_database.h"
#include "database/entity/settings.h"

namespace database {
    class SettingsRepository {
    public:
        explicit SettingsRepository(AppDatabase& database);

        SettingsEntity Get();
        std::vector<std::string> GetExclusions();

        void Save(const SettingsEntity& settings, const std::vector<std::string>& exclusions);

    private:
        AppDatabase& database_;
    };
}

#endif //COURSEWORK_SETTINGS_REPOSITORY_H
