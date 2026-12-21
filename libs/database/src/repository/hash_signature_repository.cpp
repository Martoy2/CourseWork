#include "database/repository/hash_signature_repository.h"

#include "signature_schema.h"

namespace database {
    using namespace sqlite_orm;

    HashSignatureRepository::HashSignatureRepository(SignatureDatabase& database)
        : database_(database) {
    }

    std::optional<HashSignatureEntity> HashSignatureRepository::FindByHash(const std::string& sha256) {
        auto found = database_.GetImpl().storage.get_all<HashSignatureEntity>(
            where(c(&HashSignatureEntity::sha256) == sha256),
            limit(1)
        );

        if (found.empty())
            return std::nullopt;

        return found.front();
    }

    std::int64_t HashSignatureRepository::Count() {
        return database_.GetImpl().storage.count<HashSignatureEntity>();
    }

    std::int64_t HashSignatureRepository::Add(const HashSignatureEntity& signature) {
        return database_.GetImpl().storage.insert(signature);
    }
}
