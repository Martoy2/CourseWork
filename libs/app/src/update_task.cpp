#include "app/update_task.h"

#include <exception>
#include <utility>

#include "error_text.h"

namespace app {
    static std::string StepName(core::UpdateStep step) {
        switch (step) {
            case core::UpdateStep::Checking: return "checking";
            case core::UpdateStep::Downloading: return "downloading";
            case core::UpdateStep::Verifying: return "verifying";
            case core::UpdateStep::Installing: return "installing";
        }

        return "checking";
    }

    UpdateTask::UpdateTask(Window& window, core::Updater& updater, FinishHandler on_finish)
        : window_(window), updater_(updater), on_finish_(std::move(on_finish)) {
    }

    UpdateTask::~UpdateTask() {
        stop_ = true;

        if (thread_.joinable())
            thread_.join();
    }

    void UpdateTask::Start(std::int64_t version) {
        if (thread_.joinable())
            thread_.join();

        running_ = true;
        thread_ = std::thread(&UpdateTask::Work, this, version);
    }

    void UpdateTask::OnStep(core::UpdateStep step) {
        window_.Post([this, step] { window_.Emit("updateStep", StepName(step)); });
    }

    void UpdateTask::Work(std::int64_t version) {
        auto found = false;
        auto error_text = std::string{};

        try {
            found = updater_.Download(version, *this);
        }
        catch (const std::exception& error) {
            error_text = ErrorText(error);
        }

        window_.Post([this, found, error_text] { Finish(found, error_text); });
    }

    bool UpdateTask::IsStopped() {
        return stop_;
    }

    void UpdateTask::Finish(bool found, const std::string& error) {
        running_ = false;
        on_finish_(found, error);
    }
}
