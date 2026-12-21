#include "database/repository/scan_repository.h"

#include <limits>

#include "app_schema.h"

namespace database {
    using namespace sqlite_orm;

    ScanRepository::ScanRepository(AppDatabase& database)
        : database_(database) {
    }

    std::vector<ScanEntity> ScanRepository::GetPage(std::int64_t before_id, int count, bool only_threats) {
        if (before_id == 0)
            before_id = std::numeric_limits<std::int64_t>::max();

        return database_.GetImpl().storage.get_all<ScanEntity>(
            where(
                c(&ScanEntity::id) < before_id and
                (c(only_threats) == false or in(&ScanEntity::id, select(&ThreatEntity::scan_id)))
            ),
            order_by(&ScanEntity::id).desc(),
            limit(count)
        );
    }

    std::int64_t ScanRepository::Add(const ScanEntity& scan) {
        return database_.GetImpl().storage.insert(scan);
    }

    void ScanRepository::Update(const ScanEntity& scan) {
        database_.GetImpl().storage.update(scan);
    }

    std::vector<ThreatEntity> ScanRepository::GetThreats(std::int64_t scan_id) {
        return database_.GetImpl().storage.get_all<ThreatEntity>(
            where(c(&ThreatEntity::scan_id) == scan_id),
            order_by(&ThreatEntity::id)
        );
    }

    std::optional<ThreatEntity> ScanRepository::GetThreat(std::int64_t id) {
        return database_.GetImpl().storage.get_optional<ThreatEntity>(id);
    }

    std::int64_t ScanRepository::AddThreat(const ThreatEntity& threat) {
        return database_.GetImpl().storage.insert(threat);
    }

    void ScanRepository::UpdateThreat(const ThreatEntity& threat) {
        database_.GetImpl().storage.update(threat);
    }
}
