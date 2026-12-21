#ifndef COURSEWORK_SIGN_TOOL_BUILDER_H
#define COURSEWORK_SIGN_TOOL_BUILDER_H
#include <filesystem>
#include <vector>

#include "database/entity/hash_signature.h"
#include "database/entity/signature.h"
#include "database/entity/signature_db_metadata.h"

namespace sign_tool {
    struct Source {
        database::SignatureDbInfoEntity metadata;

        std::vector<database::HashSignatureEntity> hashes;
        std::vector<database::SignatureEntity> patterns;
    };

    Source LoadSource(const std::filesystem::path& file);
    void BuildDatabase(const Source& source, const std::filesystem::path& file);
}

#endif //COURSEWORK_SIGN_TOOL_BUILDER_H
