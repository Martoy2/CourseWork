#ifndef COURSEWORK_CORE_H
#define COURSEWORK_CORE_H
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <optional>
#include <string>
#include <vector>

#include "core/file_walker.h"
#include "database/signature_database.h"
#include "database/model/danger_level.h"
#include "database/repository/hash_signature_repository.h"
#include "database/repository/signature_repository.h"
#include "engine/scanner.h"

namespace core {
    struct Threat {
        std::filesystem::path file;
        std::string name;
        std::string sha256;

        database::DangerLevel risk = database::DangerLevel::Medium;

        bool by_hash = false;
        std::size_t offset = 0;
        std::size_t size = 0;
    };

    struct ScanResult {
        std::vector<Threat> threats;

        std::size_t checked = 0;
        std::size_t skipped = 0;

        bool stopped = false;
    };

    struct DatabaseInfo {
        std::int64_t version = 0;
        std::int64_t created_at = 0;

        std::int64_t hashes = 0;
        std::int64_t patterns = 0;
    };

    class ScanListener {
    public:
        virtual ~ScanListener() = default;

        virtual void OnCount(const std::filesystem::path& file) = 0;
        virtual void OnFile(const std::filesystem::path& file, std::size_t done, std::size_t total) = 0;
        virtual void OnThreat(const Threat& threat) = 0;

        virtual bool IsStopped() = 0;
    };

    class Core {
    public:
        Core(const std::filesystem::path& signatures, const std::string& public_key);

        const DatabaseInfo& GetInfo() const { return info_; }

        std::optional<Threat> CheckFile(const std::filesystem::path& file);
        ScanResult Scan(const ScanOptions& options, ScanListener& listener);

    private:
        void LoadSignatures();
        void LoadInfo();

        std::optional<Threat> CheckData(const std::filesystem::path& file, const std::vector<std::uint8_t>& data);

        database::SignatureDatabase database_;
        database::SignatureRepository signatures_;
        database::HashSignatureRepository hashes_;

        engine::Scanner scanner_;
        DatabaseInfo info_;
    };
}

#endif //COURSEWORK_CORE_H
