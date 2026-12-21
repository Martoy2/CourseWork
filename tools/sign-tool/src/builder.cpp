#include "builder.h"

#include <ctime>
#include <stdexcept>
#include <string>

#include <nlohmann/json.hpp>

#include "database/signature_database.h"
#include "database/repository/hash_signature_repository.h"
#include "database/repository/signature_repository.h"
#include "engine/file.h"
#include "engine/pattern.h"

namespace sign_tool {
    static database::DangerLevel ReadRisk(const nlohmann::json& item, const std::string& name) {
        auto risk = item.at("risk").get<int>();

        if (risk < 0 || risk > 2)
            throw std::runtime_error("bad risk: " + name);

        return static_cast<database::DangerLevel>(risk);
    }

    static bool IsSha256(const std::string& hash) {
        return hash.size() == 64 && hash.find_first_not_of("0123456789abcdefABCDEF") == std::string::npos;
    }

    Source LoadSource(const std::filesystem::path& file) {
        auto json = nlohmann::json::parse(engine::ReadFile(file));
        auto now = static_cast<std::int64_t>(std::time(nullptr));
        auto source = Source{};

        source.metadata.version = json.at("version").get<std::int64_t>();
        source.metadata.created_at = now;

        if (source.metadata.version < 1)
            throw std::runtime_error("version must be 1 or greater");

        for (const auto& item : json.at("hashes")) {
            database::HashSignatureEntity hash;
            hash.name = item.at("name").get<std::string>();
            hash.sha256 = item.at("sha256").get<std::string>();
            hash.SetRisk(ReadRisk(item, hash.name));
            hash.added_at = now;

            if (!IsSha256(hash.sha256))
                throw std::runtime_error("bad sha256: " + hash.name);

            source.hashes.push_back(hash);
        }

        for (const auto& item : json.at("patterns")) {
            database::SignatureEntity signature;
            signature.name = item.at("name").get<std::string>();
            signature.pattern = item.at("pattern").get<std::string>();
            signature.SetRisk(ReadRisk(item, signature.name));
            signature.added_at = now;

            if (item.contains("description"))
                signature.description = item.at("description").get<std::string>();

            if (!engine::ParseSignature(signature.name, signature.pattern))
                throw std::runtime_error("bad pattern: " + signature.name);

            source.patterns.push_back(signature);
        }

        return source;
    }

    void BuildDatabase(const Source& source, const std::filesystem::path& file) {
        database::SignatureDatabase db(file, database::SignatureDbMode::Create);
        database::SignatureRepository signatures(db);
        database::HashSignatureRepository hashes(db);

        for (const auto& hash : source.hashes)
            hashes.Add(hash);

        for (const auto& signature : source.patterns)
            signatures.Add(signature);

        signatures.SetMetadata(source.metadata);
    }
}
