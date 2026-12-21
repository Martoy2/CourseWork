#ifndef COURSEWORK_APP_ERROR_TEXT_H
#define COURSEWORK_APP_ERROR_TEXT_H
#include <exception>
#include <string>

namespace app {
    std::string ErrorText(const std::exception& error);
}

#endif //COURSEWORK_APP_ERROR_TEXT_H
