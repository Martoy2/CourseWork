#ifndef COURSEWORK_SETTINGS_H
#define COURSEWORK_SETTINGS_H
#include <cstdint>
#include <string>

namespace database {
    struct SettingsEntity {
        std::int64_t id = 1;

        std::string theme = "system";
        std::int64_t max_file_size_mb = 64;
    };

    struct ExclusionEntity {
        std::int64_t id = 0;

        std::string path;
    };
}

#endif //COURSEWORK_SETTINGS_H
