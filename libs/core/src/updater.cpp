#include "core/updater.h"

#include <stdexcept>
#include <system_error>
#include <utility>

#include "core/core.h"
#include "download.h"
#include "engine/file.h"

namespace core {
    static constexpr std::int64_t kMaxSignatureSize = 1024;
    static constexpr std::int64_t kMaxDatabaseSize = 1024 * 1024 * 1024;

    static std::filesystem::path SignatureOf(std::filesystem::path file) {
        file += ".sig";
        return file;
    }

    static bool IsSame(const std::filesystem::path& left, const std::filesystem::path& right) {
        std::error_code error;

        if (!std::filesystem::exists(left, error) || !std::filesystem::exists(right, error))
            return false;

        return engine::ReadFile(left) == engine::ReadFile(right);
    }

    Updater::Updater(std::filesystem::path signatures, std::string public_key, std::string url)
        : signatures_(std::move(signatures)),
          downloaded_(signatures_),
          public_key_(std::move(public_key)),
          url_(std::move(url)) {
        downloaded_ += ".new";
    }

    bool Updater::Download(std::int64_t version, UpdateListener& listener) {
        listener.OnStep(UpdateStep::Checking);

        if (url_.empty())
            throw std::runtime_error("Адрес обновлений не указан");

        std::filesystem::create_directories(signatures_.parent_path());

        // подпись весит 64 байта: если она та же, то и база та же
        DownloadFile(url_ + ".sig", SignatureOf(downloaded_), kMaxSignatureSize, listener);

        if (version > 0 && IsSame(SignatureOf(downloaded_), SignatureOf(signatures_)))
            return false;

        listener.OnStep(UpdateStep::Downloading);
        DownloadFile(url_, downloaded_, kMaxDatabaseSize, listener);

        // Core сам проверит подпись и что база открывается
        listener.OnStep(UpdateStep::Verifying);
        auto new_version = Core(downloaded_, public_key_).GetInfo().version;

        // старую базу с настоящей подписью могли подсунуть вместо новой
        if (new_version < version)
            throw std::runtime_error("На сервере база старее установленной");

        return new_version > version;
    }

    void Updater::Install() {
        std::filesystem::rename(downloaded_, signatures_);
        std::filesystem::rename(SignatureOf(downloaded_), SignatureOf(signatures_));
    }
}
