#ifndef COURSEWORK_SIGNATURE_DATABASE_H
#define COURSEWORK_SIGNATURE_DATABASE_H
#include <filesystem>
#include <memory>

namespace database {
    enum class SignatureDbMode {
        ReadOnly,
        Create
    };

    class SignatureDatabase {
    public:
        SignatureDatabase(const std::filesystem::path& file, SignatureDbMode mode);
        ~SignatureDatabase();

        SignatureDatabase(const SignatureDatabase&) = delete;
        SignatureDatabase& operator=(const SignatureDatabase&) = delete;

        struct Impl;
        Impl& GetImpl() noexcept { return *impl_; }

    private:
        std::unique_ptr<Impl> impl_;
    };
}

#endif //COURSEWORK_SIGNATURE_DATABASE_H
