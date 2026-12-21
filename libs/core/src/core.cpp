#include "core/core.h"

#include <algorithm>
#include <exception>
#include <stdexcept>

#include "engine/file.h"
#include "engine/sha256.h"
#include "engine/verify.h"

namespace core {
    static const std::filesystem::path& Verified(const std::filesystem::path& file, const std::string& public_key) {
        if (!engine::VerifyFile(file, public_key))
            throw std::runtime_error("Подпись базы сигнатур не совпадает");

        return file;
    }

    Core::Core(const std::filesystem::path& signatures, const std::string& public_key)
        : database_(Verified(signatures, public_key), database::SignatureDbMode::ReadOnly),
          signatures_(database_),
          hashes_(database_) {
        LoadSignatures();
        LoadInfo();
    }

    std::optional<Threat> Core::CheckFile(const std::filesystem::path& file) {
        return CheckData(file, engine::ReadFile(file));
    }

    ScanResult Core::Scan(const ScanOptions& options, ScanListener& listener) {
        auto result = ScanResult{};
        std::size_t total = 0;

        FileWalker counter(options);

        while (auto file = counter.Next()) {
            if (listener.IsStopped()) {
                result.stopped = true;
                return result;
            }

            ++total;
            listener.OnCount(*file);
        }

        FileWalker walker(options);
        std::size_t done = 0;
        std::size_t unread = 0;

        while (auto file = walker.Next()) {
            if (listener.IsStopped()) {
                result.stopped = true;
                break;
            }

            ++done;
            listener.OnFile(*file, done, std::max(done, total));

            auto data = std::vector<std::uint8_t>{};

            try {
                data = engine::ReadFile(*file);
            }
            catch (const std::exception&) {
                ++unread;
                continue;
            }

            if (auto threat = CheckData(*file, data)) {
                result.threats.push_back(*threat);
                listener.OnThreat(*threat);
            }

            ++result.checked;
        }

        result.skipped = walker.GetSkipped() + unread;
        return result;
    }

    void Core::LoadSignatures() {
        std::int64_t last_id = 0;

        while (true) {
            auto page = signatures_.GetPage(last_id, 500);

            if (page.empty())
                break;

            for (const auto& signature : page)
                scanner_.AddSignature(signature.name, signature.pattern);

            last_id = page.back().id;
        }
    }

    void Core::LoadInfo() {
        if (auto metadata = signatures_.GetMetadata()) {
            info_.version = metadata->version;
            info_.created_at = metadata->created_at;
        }

        info_.hashes = hashes_.Count();
        info_.patterns = signatures_.Count();
    }

    std::optional<Threat> Core::CheckData(const std::filesystem::path& file, const std::vector<std::uint8_t>& data) {
        auto threat = Threat{};
        threat.file = file;
        threat.sha256 = engine::Sha256(data);
        threat.size = data.size();

        if (auto known = hashes_.FindByHash(threat.sha256)) {
            threat.name = known->name;
            threat.risk = known->GetRisk();
            threat.by_hash = true;

            return threat;
        }

        auto match = scanner_.ScanBuffer(data);

        if (!match)
            return std::nullopt;

        threat.name = match->name;
        threat.offset = match->offset;

        if (auto signature = signatures_.FindByName(match->name))
            threat.risk = signature->GetRisk();

        return threat;
    }
}
