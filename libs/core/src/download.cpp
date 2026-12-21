#include "download.h"

#include <cstddef>
#include <fstream>
#include <memory>
#include <stdexcept>

#include <curl/curl.h>

namespace core {
    struct Target {
        std::ofstream stream;

        std::int64_t size = 0;
        std::int64_t max_size = 0;
    };

    static std::size_t OnData(char* data, std::size_t, std::size_t size, void* user) {
        auto target = static_cast<Target*>(user);
        target->size += static_cast<std::int64_t>(size);

        if (target->size > target->max_size)
            return 0; // curl прервёт скачивание

        target->stream.write(data, static_cast<std::streamsize>(size));
        return target->stream ? size : 0;
    }

    static int OnProgress(void* user, curl_off_t, curl_off_t, curl_off_t, curl_off_t) {
        return static_cast<UpdateListener*>(user)->IsStopped() ? 1 : 0;
    }

    // по HTTP/2 curl не всегда возвращает точный код, поэтому сначала смотрим на ответ сервера
    static std::string ErrorText(CURLcode code, long status, const Target& target) {
        if (status == 404)
            return "На сервере нет базы сигнатур";

        if (status >= 400)
            return "Сервер обновлений ответил ошибкой " + std::to_string(status);

        if (target.size > target.max_size)
            return "Файл на сервере слишком большой";

        if (!target.stream)
            return "Не удалось сохранить скачанную базу";

        switch (code) {
            case CURLE_COULDNT_RESOLVE_HOST:
            case CURLE_COULDNT_CONNECT:
            case CURLE_SSL_CONNECT_ERROR:
                return "Нет связи с сервером обновлений. Проверьте интернет";
            case CURLE_OPERATION_TIMEDOUT:
                return "Сервер обновлений не отвечает";
            case CURLE_ABORTED_BY_CALLBACK:
                return "Обновление остановлено";
            default:
                return std::string("Не удалось скачать базу: ") + curl_easy_strerror(code);
        }
    }

    void DownloadFile(const std::string& url, const std::filesystem::path& file, std::int64_t max_size, UpdateListener& listener) {
        auto target = Target{};
        target.stream.open(file, std::ios::binary | std::ios::trunc);
        target.max_size = max_size;

        auto curl = std::unique_ptr<CURL, decltype(&curl_easy_cleanup)>(curl_easy_init(), curl_easy_cleanup);

        if (!target.stream || !curl)
            throw std::runtime_error("Не удалось сохранить скачанную базу");

        curl_easy_setopt(curl.get(), CURLOPT_URL, url.c_str());
        curl_easy_setopt(curl.get(), CURLOPT_FAILONERROR, 1L);
        curl_easy_setopt(curl.get(), CURLOPT_NOSIGNAL, 1L);

        // GitHub отдаёт файлы релиза через перенаправление
        curl_easy_setopt(curl.get(), CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(curl.get(), CURLOPT_MAXREDIRS, 5L);
        curl_easy_setopt(curl.get(), CURLOPT_REDIR_PROTOCOLS_STR, "https");

        curl_easy_setopt(curl.get(), CURLOPT_CONNECTTIMEOUT, 15L);
        curl_easy_setopt(curl.get(), CURLOPT_LOW_SPEED_LIMIT, 1L);
        curl_easy_setopt(curl.get(), CURLOPT_LOW_SPEED_TIME, 30L);

        curl_easy_setopt(curl.get(), CURLOPT_WRITEFUNCTION, OnData);
        curl_easy_setopt(curl.get(), CURLOPT_WRITEDATA, &target);

        curl_easy_setopt(curl.get(), CURLOPT_NOPROGRESS, 0L);
        curl_easy_setopt(curl.get(), CURLOPT_XFERINFOFUNCTION, OnProgress);
        curl_easy_setopt(curl.get(), CURLOPT_XFERINFODATA, &listener);

        auto code = curl_easy_perform(curl.get());
        target.stream.close();

        if (code == CURLE_OK && target.stream)
            return;

        long status = 0;
        curl_easy_getinfo(curl.get(), CURLINFO_RESPONSE_CODE, &status);

        throw std::runtime_error(ErrorText(code, status, target));
    }
}
