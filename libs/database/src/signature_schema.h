#ifndef COURSEWORK_SIGNATURE_SCHEMA_H
#define COURSEWORK_SIGNATURE_SCHEMA_H
#include <string>

#include <sqlite_orm/sqlite_orm.h>

#include "database/signature_database.h"
#include "database/entity/hash_signature.h"
#include "database/entity/signature.h"
#include "database/entity/signature_db_metadata.h"

namespace database::schema {
    inline auto MakeSignatureStorage(const std::string& file) {
        using namespace sqlite_orm;

        return make_storage(
            file,

            make_table(
                "signatures",
                make_column("id", &SignatureEntity::id, primary_key().autoincrement()),

                make_column("name", &SignatureEntity::name, unique()),
                make_column("pattern", &SignatureEntity::pattern),

                make_column("risk", &SignatureEntity::risk),
                make_column("description", &SignatureEntity::description),

                make_column("added_at", &SignatureEntity::added_at)
            ),

            make_table(
                "hash_signatures",
                make_column("id", &HashSignatureEntity::id, primary_key().autoincrement()),

                make_column("sha256", &HashSignatureEntity::sha256, unique(), collate_nocase()),
                make_column("name", &HashSignatureEntity::name),

                make_column("risk", &HashSignatureEntity::risk),

                make_column("added_at", &HashSignatureEntity::added_at)
            ),

            make_table(
                "metadata",
                make_column("id", &SignatureDbInfoEntity::id, primary_key()),

                make_column("version", &SignatureDbInfoEntity::version),

                make_column("created_at", &SignatureDbInfoEntity::created_at)
            )
        );
    }

    using SignatureStorage = decltype(MakeSignatureStorage(""));
}

namespace database {
    struct SignatureDatabase::Impl {
        schema::SignatureStorage storage;
    };
}

#endif //COURSEWORK_SIGNATURE_SCHEMA_H
