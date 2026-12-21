#ifndef COURSEWORK_SIGNATURE_REPOSITORY_H
#define COURSEWORK_SIGNATURE_REPOSITORY_H
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "database/signature_database.h"
#include "database/entity/signature.h"
#include "database/entity/signature_db_metadata.h"

namespace database {
    class SignatureRepository {
    public:
        explicit SignatureRepository(SignatureDatabase& database);

        std::vector<SignatureEntity> GetPage(std::int64_t after_id, int count);
        std::optional<SignatureEntity> FindByName(const std::string& name);
        std::optional<SignatureDbInfoEntity> GetMetadata();

        std::int64_t Count();

        std::int64_t Add(const SignatureEntity& signature);
        void SetMetadata(const SignatureDbInfoEntity& metadata);

    private:
        SignatureDatabase& database_;
    };
}

#endif //COURSEWORK_SIGNATURE_REPOSITORY_H
