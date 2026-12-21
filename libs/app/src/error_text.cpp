#include "error_text.h"

#include <filesystem>
#include <system_error>

namespace app {
    std::string ErrorText(const std::exception& error) {
        auto file_error = dynamic_cast<const std::filesystem::filesystem_error*>(&error);

        if (!file_error)
            return error.what();

        auto path = file_error->path1().string();
        auto code = file_error->code();

        if (code == std::errc::no_such_file_or_directory)
            return "Файл не найден: " + path;

        if (code == std::errc::permission_denied || code == std::errc::operation_not_permitted)
            return "Нет прав на файл: " + path;

        return error.what();
    }
}
