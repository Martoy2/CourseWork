#ifndef COURSEWORK_HASH_SIGNATURE_REPOSITORY_H
#define COURSEWORK_HASH_SIGNATURE_REPOSITORY_H
#include <cstdint>
#include <optional>
#include <string>

#include "database/signature_database.h"
#include "database/entity/hash_signature.h"

namespace database {
    class HashSignatureRepository {
    public:
        explicit HashSignatureRepository(SignatureDatabase& database);

        std::optional<HashSignatureEntity> FindByHash(const std::string& sha256);

        std::int64_t Count();

        std::int64_t Add(const HashSignatureEntity& signature);

    private:
        SignatureDatabase& database_;
    };
}

#endif //COURSEWORK_HASH_SIGNATURE_REPOSITORY_H
