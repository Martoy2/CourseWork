#ifndef COURSEWORK_CORE_QUARANTINE_H
#define COURSEWORK_CORE_QUARANTINE_H
#include <cstdint>
#include <filesystem>

#include "database/app_database.h"
#include "database/entity/threat.h"
#include "database/repository/quarantine_repository.h"

namespace core {
    class Quarantine {
    public:
        Quarantine(database::AppDatabase& database, const std::filesystem::path& folder);

        std::int64_t Put(const database::ThreatEntity& threat);
        void Restore(std::int64_t id);
        void Delete(std::int64_t id);

    private:
        database::QuarantineEntity Find(std::int64_t id);

        database::QuarantineRepository items_;
        std::filesystem::path folder_;
    };
}

#endif //COURSEWORK_CORE_QUARANTINE_H
