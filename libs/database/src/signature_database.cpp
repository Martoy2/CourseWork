#include "database/signature_database.h"

#include <stdexcept>

#include "signature_schema.h"

namespace database {
    SignatureDatabase::SignatureDatabase(const std::filesystem::path& file, SignatureDbMode mode)
        : impl_(std::make_unique<Impl>(Impl{schema::MakeSignatureStorage(file.string())})) {
        auto& storage = impl_->storage;

        if (mode == SignatureDbMode::ReadOnly) {
            if (!std::filesystem::exists(file)) {
                throw std::runtime_error("База сигнатур не найдена: " + file.string());
            }

            storage.on_open = [](sqlite3* db) {
                sqlite3_exec(db, "PRAGMA query_only = ON;", nullptr, nullptr, nullptr);
            };
            storage.open_forever();
        } else {
            std::filesystem::remove(file);

            storage.open_forever();
            storage.sync_schema();
        }
    }

    SignatureDatabase::~SignatureDatabase() = default;
}
