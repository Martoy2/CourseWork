#ifndef COURSEWORK_APP_SCHEMA_H
#define COURSEWORK_APP_SCHEMA_H
#include <string>

#include <sqlite_orm/sqlite_orm.h>

#include "database/app_database.h"
#include "database/entity/quarantine.h"
#include "database/entity/scan.h"
#include "database/entity/settings.h"
#include "database/entity/threat.h"

namespace database::schema {
    inline auto MakeAppStorage(const std::string& file) {
        using namespace sqlite_orm;

        return make_storage(
            file,

            make_index("threats_scan_id", &ThreatEntity::scan_id),

            make_table(
                "scans",
                make_column("id", &ScanEntity::id, primary_key().autoincrement()),

                make_column("kind", &ScanEntity::kind),
                make_column("status", &ScanEntity::status),

                make_column("path", &ScanEntity::path),

                make_column("checked", &ScanEntity::checked),
                make_column("skipped", &ScanEntity::skipped),

                make_column("db_version", &ScanEntity::db_version),

                make_column("started_at", &ScanEntity::started_at),
                make_column("finished_at", &ScanEntity::finished_at)
            ),

            make_table(
                "threats",
                make_column("id", &ThreatEntity::id, primary_key().autoincrement()),
                make_column("scan_id", &ThreatEntity::scan_id),

                make_column("path", &ThreatEntity::path),
                make_column("name", &ThreatEntity::name),
                make_column("sha256", &ThreatEntity::sha256),

                make_column("risk", &ThreatEntity::risk),
                make_column("state", &ThreatEntity::state),

                make_column("by_hash", &ThreatEntity::by_hash),
                make_column("offset", &ThreatEntity::offset),
                make_column("size", &ThreatEntity::size),

                foreign_key(&ThreatEntity::scan_id).references(&ScanEntity::id)
            ),

            make_table(
                "quarantine",
                make_column("id", &QuarantineEntity::id, primary_key().autoincrement()),
                make_column("threat_id", &QuarantineEntity::threat_id),

                make_column("path", &QuarantineEntity::path),
                make_column("stored_name", &QuarantineEntity::stored_name, unique()),

                make_column("name", &QuarantineEntity::name),
                make_column("sha256", &QuarantineEntity::sha256),

                make_column("risk", &QuarantineEntity::risk),
                make_column("by_hash", &QuarantineEntity::by_hash),

                make_column("size", &QuarantineEntity::size),
                make_column("permissions", &QuarantineEntity::permissions),

                make_column("added_at", &QuarantineEntity::added_at)
            ),

            make_table(
                "settings",
                make_column("id", &SettingsEntity::id, primary_key()),

                make_column("theme", &SettingsEntity::theme),
                make_column("max_file_size_mb", &SettingsEntity::max_file_size_mb)
            ),

            make_table(
                "exclusions",
                make_column("id", &ExclusionEntity::id, primary_key().autoincrement()),

                make_column("path", &ExclusionEntity::path)
            )
        );
    }

    using AppStorage = decltype(MakeAppStorage(""));
}

namespace database {
    struct AppDatabase::Impl {
        schema::AppStorage storage;
    };
}

#endif //COURSEWORK_APP_SCHEMA_H
