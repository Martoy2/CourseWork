#ifndef COURSEWORK_APP_UPDATE_TASK_H
#define COURSEWORK_APP_UPDATE_TASK_H
#include <atomic>
#include <cstdint>
#include <functional>
#include <string>
#include <thread>

#include "app/window.h"
#include "core/updater.h"

namespace app {
    class UpdateTask : private core::UpdateListener {
    public:
        using FinishHandler = std::function<void(bool found, const std::string& error)>;

        UpdateTask(Window& window, core::Updater& updater, FinishHandler on_finish);
        ~UpdateTask() override;

        void Start(std::int64_t version);
        bool IsRunning() const { return running_; }

    private:
        void Work(std::int64_t version);
        void OnStep(core::UpdateStep step) override;
        bool IsStopped() override;

        void Finish(bool found, const std::string& error);

        Window& window_;
        core::Updater& updater_;
        FinishHandler on_finish_;

        bool running_ = false;
        std::thread thread_;
        std::atomic<bool> stop_ = false;
    };
}

#endif //COURSEWORK_APP_UPDATE_TASK_H
