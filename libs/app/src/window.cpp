#include "app/window.h"

#include <cstddef>
#include <exception>

#include "error_text.h"
#include "json.h"
#include "title_bar.h"

extern const unsigned char kIndexHtml[];
extern const std::size_t kIndexHtmlSize;

namespace app {
#ifdef NDEBUG
    static constexpr bool kDebug = false;
#else
    static constexpr bool kDebug = true;
#endif

    Window::Window()
        : webview_(kDebug, nullptr) {
    }

    Window::~Window() {
        closed_ = true;
    }

    void Window::Run() {
        webview_.set_title("DLYB");
        webview_.set_size(900, 620, WEBVIEW_HINT_MIN);
        webview_.set_size(1100, 760, WEBVIEW_HINT_NONE);

#ifdef __APPLE__
        HideTitleBar(webview_.window().value());
        webview_.init("document.documentElement.dataset.titlebar = 'overlay'");
#endif

        webview_.set_html(std::string(reinterpret_cast<const char*>(kIndexHtml), kIndexHtmlSize));
        webview_.run();

        closed_ = true;
    }

    void Window::Bind(const std::string& name, const Handler& handler) {
        auto callback = [this, handler](const std::string& call, const std::string& args, void*) {
            try {
                Resolve(call, handler(Json::parse(args)));
            }
            catch (const std::exception& error) {
                Reject(call, ErrorText(error));
            }
        };

        webview_.bind("dlyb_" + name, callback, nullptr);
    }

    void Window::BindLate(const std::string& name, const LateHandler& handler) {
        auto callback = [this, handler](const std::string& call, const std::string&, void*) {
            try {
                handler(call);
            }
            catch (const std::exception& error) {
                Reject(call, ErrorText(error));
            }
        };

        webview_.bind("dlyb_" + name, callback, nullptr);
    }

    void Window::Resolve(const std::string& call, const Json& result) {
        webview_.resolve(call, 0, Dump(result));
    }

    void Window::Reject(const std::string& call, const std::string& error) {
        webview_.resolve(call, 1, Dump(error));
    }

    void Window::Emit(const std::string& event, const Json& data) {
        if (!closed_)
            webview_.eval("window.dlybEvents?." + event + "(" + Dump(data) + ")");
    }

    void Window::Post(const std::function<void()>& task) {
        webview_.dispatch([this, task] {
            if (!closed_)
                task();
        });
    }
}
