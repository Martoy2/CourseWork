#ifndef COURSEWORK_QUARANTINE_REPOSITORY_H
#define COURSEWORK_QUARANTINE_REPOSITORY_H
#include <cstdint>
#include <optional>
#include <vector>

#include "database/app_database.h"
#include "database/entity/quarantine.h"

namespace database {
    class QuarantineRepository {
    public:
        explicit QuarantineRepository(AppDatabase& database);

        // новые сверху, before_id = 0 — первая страница
        std::vector<QuarantineEntity> GetPage(std::int64_t before_id, int count);
        std::optional<QuarantineEntity> Get(std::int64_t id);

        std::int64_t Count();

        std::int64_t Add(const QuarantineEntity& item);
        void Remove(std::int64_t id);

    private:
        AppDatabase& database_;
    };
}

#endif //COURSEWORK_QUARANTINE_REPOSITORY_H
