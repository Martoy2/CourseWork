#ifndef COURSEWORK_CORE_UPDATER_H
#define COURSEWORK_CORE_UPDATER_H
#include <cstdint>
#include <filesystem>
#include <string>

namespace core {
    enum class UpdateStep {
        Checking,
        Downloading,
        Verifying,
        Installing
    };

    class UpdateListener {
    public:
        virtual ~UpdateListener() = default;

        virtual void OnStep(UpdateStep step) = 0;
        virtual bool IsStopped() = 0;
    };

    class Updater {
    public:
        Updater(std::filesystem::path signatures, std::string public_key, std::string url);

        // version = 0, если рабочей базы ещё нет; false — новее ничего нет
        bool Download(std::int64_t version, UpdateListener& listener);

        // старая база к этому моменту должна быть закрыта
        void Install();

    private:
        std::filesystem::path signatures_;
        std::filesystem::path downloaded_;

        std::string public_key_;
        std::string url_;
    };
}

#endif //COURSEWORK_CORE_UPDATER_H
