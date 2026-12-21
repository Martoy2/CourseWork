#include "database/repository/signature_repository.h"

#include "signature_schema.h"

namespace database {
    using namespace sqlite_orm;

    SignatureRepository::SignatureRepository(SignatureDatabase& database)
        : database_(database) {
    }

    std::vector<SignatureEntity> SignatureRepository::GetPage(std::int64_t after_id, int count) {
        return database_.GetImpl().storage.get_all<SignatureEntity>(
            where(c(&SignatureEntity::id) > after_id),
            order_by(&SignatureEntity::id),
            limit(count)
        );
    }

    std::optional<SignatureEntity> SignatureRepository::FindByName(const std::string& name) {
        auto found = database_.GetImpl().storage.get_all<SignatureEntity>(
            where(c(&SignatureEntity::name) == name),
            limit(1)
        );

        if (found.empty())
            return std::nullopt;

        return found.front();
    }

    std::optional<SignatureDbInfoEntity> SignatureRepository::GetMetadata() {
        return database_.GetImpl().storage.get_optional<SignatureDbInfoEntity>(1);
    }

    std::int64_t SignatureRepository::Count() {
        return database_.GetImpl().storage.count<SignatureEntity>();
    }

    std::int64_t SignatureRepository::Add(const SignatureEntity& signature) {
        return database_.GetImpl().storage.insert(signature);
    }

    void SignatureRepository::SetMetadata(const SignatureDbInfoEntity& metadata) {
        database_.GetImpl().storage.replace(metadata);
    }
}
