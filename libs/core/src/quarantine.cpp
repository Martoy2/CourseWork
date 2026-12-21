#include "core/quarantine.h"

#include <ctime>
#include <fstream>
#include <random>
#include <stdexcept>

#include "engine/file.h"
#include "engine/sha256.h"

namespace core {
    static constexpr auto kOwnerOnly = std::filesystem::perms::owner_read | std::filesystem::perms::owner_write;

    // чтобы файл в карантине нельзя было запустить
    static void Xor(std::vector<std::uint8_t>& data) {
        for (auto& byte : data)
            byte ^= 0xA5;
    }

    static std::string RandomName() {
        std::random_device random;
        auto name = std::string{};

        for (auto i = 0; i < 32; ++i)
            name += "0123456789abcdef"[random() % 16];

        return name + ".q";
    }

    static void WriteFile(const std::filesystem::path& file, const std::vector<std::uint8_t>& data) {
        std::ofstream stream(file, std::ios::binary);
        std::error_code error;
        std::filesystem::permissions(file, kOwnerOnly, error);

        stream.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
        stream.close();

        if (!stream) {
            std::filesystem::remove(file, error);
            throw std::runtime_error("Не удалось записать файл: " + file.string());
        }
    }

    Quarantine::Quarantine(database::AppDatabase& database, const std::filesystem::path& folder)
        : items_(database), folder_(folder) {
        std::filesystem::create_directories(folder_);
        std::filesystem::permissions(folder_, std::filesystem::perms::owner_all);
    }

    std::int64_t Quarantine::Put(const database::ThreatEntity& threat) {
        auto file = std::filesystem::canonical(threat.path);
        auto data = engine::ReadFile(file);

        if (engine::Sha256(data) != threat.sha256)
            throw std::runtime_error("Файл изменился после проверки: " + file.string());

        database::QuarantineEntity item;
        item.threat_id = threat.id;
        item.path = file.string();
        item.stored_name = RandomName();
        item.name = threat.name;
        item.sha256 = threat.sha256;
        item.risk = threat.risk;
        item.by_hash = threat.by_hash;
        item.size = static_cast<std::int64_t>(data.size());
        item.permissions = static_cast<std::int32_t>(std::filesystem::status(file).permissions());
        item.added_at = std::time(nullptr);

        auto stored = folder_ / item.stored_name;

        Xor(data);
        WriteFile(stored, data);

        std::int64_t id = 0;

        // оригинал удаляем последним, при ошибке всё откатываем
        try {
            id = items_.Add(item);
            std::filesystem::remove(file);
        }
        catch (...) {
            std::error_code error;
            std::filesystem::remove(stored, error);

            if (id)
                items_.Remove(id);

            throw;
        }

        return id;
    }

    void Quarantine::Restore(std::int64_t id) {
        auto item = Find(id);
        auto stored = folder_ / item.stored_name;
        auto file = std::filesystem::path(item.path);

        auto data = engine::ReadFile(stored);
        Xor(data);

        if (engine::Sha256(data) != item.sha256)
            throw std::runtime_error("Файл в карантине повреждён: " + item.stored_name);

        if (std::filesystem::exists(std::filesystem::symlink_status(file)))
            throw std::runtime_error("На этом месте уже есть файл: " + file.string());

        std::filesystem::create_directories(file.parent_path());
        WriteFile(file, data);
        std::filesystem::permissions(file, static_cast<std::filesystem::perms>(item.permissions));

        items_.Remove(id);
        std::filesystem::remove(stored);
    }

    void Quarantine::Delete(std::int64_t id) {
        auto item = Find(id);

        std::filesystem::remove(folder_ / item.stored_name);
        items_.Remove(id);
    }

    database::QuarantineEntity Quarantine::Find(std::int64_t id) {
        auto item = items_.Get(id);

        if (!item)
            throw std::runtime_error("Файла нет в карантине");

        return *item;
    }
}
