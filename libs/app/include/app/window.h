#ifndef COURSEWORK_APP_WINDOW_H
#define COURSEWORK_APP_WINDOW_H
#include <functional>
#include <string>

#include <nlohmann/json.hpp>
#include <webview/webview.h>

namespace app {
    using Json = nlohmann::json;

    class Window {
    public:
        using Handler = std::function<Json(const Json& args)>;

        using LateHandler = std::function<void(const std::string& call)>;

        Window();
        ~Window();

        void Run();

        void Bind(const std::string& name, const Handler& handler);
        void BindLate(const std::string& name, const LateHandler& handler);

        void Resolve(const std::string& call, const Json& result);
        void Reject(const std::string& call, const std::string& error);

        void Emit(const std::string& event, const Json& data);

        void Post(const std::function<void()>& task);

    private:
        bool closed_ = false;
        webview::webview webview_;
    };
}

#endif //COURSEWORK_APP_WINDOW_H
