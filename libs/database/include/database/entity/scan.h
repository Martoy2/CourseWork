#ifndef COURSEWORK_SCAN_H
#define COURSEWORK_SCAN_H
#include <cstdint>
#include <string>

#include "database/model/scan_kind.h"
#include "database/model/scan_status.h"

namespace database {
    struct ScanEntity {
        std::int64_t id = 0;

        std::int32_t kind = static_cast<std::int32_t>(ScanKind::Full);
        std::int32_t status = static_cast<std::int32_t>(ScanStatus::Failed); // пока проверка не закончилась

        std::string path;

        std::int64_t checked = 0;
        std::int64_t skipped = 0;

        std::int64_t db_version = 0;

        std::int64_t started_at = 0;
        std::int64_t finished_at = 0;

        ScanKind GetKind() const { return static_cast<ScanKind>(kind); }
        void SetKind(ScanKind value) { kind = static_cast<std::int32_t>(value); }

        ScanStatus GetStatus() const { return static_cast<ScanStatus>(status); }
        void SetStatus(ScanStatus value) { status = static_cast<std::int32_t>(value); }
    };
}

#endif //COURSEWORK_SCAN_H
