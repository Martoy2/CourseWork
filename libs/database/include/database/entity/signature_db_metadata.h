#ifndef COURSEWORK_SIGNATURE_DB_METADATA_H
#define COURSEWORK_SIGNATURE_DB_METADATA_H
#include <cstdint>

namespace database {
    struct SignatureDbInfoEntity {
        std::int64_t id = 1;
        std::int64_t version = 0;
        std::int64_t created_at = 0;
    };
}

#endif //COURSEWORK_SIGNATURE_DB_METADATA_H