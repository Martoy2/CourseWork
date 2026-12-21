#ifndef COURSEWORK_SCAN_REPOSITORY_H
#define COURSEWORK_SCAN_REPOSITORY_H
#include <cstdint>
#include <optional>
#include <vector>

#include "database/app_database.h"
#include "database/entity/scan.h"
#include "database/entity/threat.h"

namespace database {
    class ScanRepository {
    public:
        explicit ScanRepository(AppDatabase& database);

        // новые сверху, before_id = 0 — первая страница
        std::vector<ScanEntity> GetPage(std::int64_t before_id, int count, bool only_threats = false);

        std::int64_t Add(const ScanEntity& scan);
        void Update(const ScanEntity& scan);

        std::vector<ThreatEntity> GetThreats(std::int64_t scan_id);
        std::optional<ThreatEntity> GetThreat(std::int64_t id);

        std::int64_t AddThreat(const ThreatEntity& threat);
        void UpdateThreat(const ThreatEntity& threat);

    private:
        AppDatabase& database_;
    };
}

#endif //COURSEWORK_SCAN_REPOSITORY_H
