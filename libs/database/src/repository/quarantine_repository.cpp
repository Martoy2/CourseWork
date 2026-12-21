#include "database/repository/quarantine_repository.h"

#include <limits>

#include "app_schema.h"

namespace database {
    using namespace sqlite_orm;

    QuarantineRepository::QuarantineRepository(AppDatabase& database)
        : database_(database) {
    }

    std::vector<QuarantineEntity> QuarantineRepository::GetPage(std::int64_t before_id, int count) {
        if (before_id == 0)
            before_id = std::numeric_limits<std::int64_t>::max();

        return database_.GetImpl().storage.get_all<QuarantineEntity>(
            where(c(&QuarantineEntity::id) < before_id),
            order_by(&QuarantineEntity::id).desc(),
            limit(count)
        );
    }

    std::optional<QuarantineEntity> QuarantineRepository::Get(std::int64_t id) {
        return database_.GetImpl().storage.get_optional<QuarantineEntity>(id);
    }

    std::int64_t QuarantineRepository::Count() {
        return database_.GetImpl().storage.count<QuarantineEntity>();
    }

    std::int64_t QuarantineRepository::Add(const QuarantineEntity& item) {
        return database_.GetImpl().storage.insert(item);
    }

    void QuarantineRepository::Remove(std::int64_t id) {
        database_.GetImpl().storage.remove<QuarantineEntity>(id);
    }
}
