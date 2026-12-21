# интерфейс вшивается в программу как массив байт
set(INDEX_HTML ${CMAKE_SOURCE_DIR}/ui/index.html)
set(INDEX_CPP ${CMAKE_CURRENT_BINARY_DIR}/index_html.cpp)
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS ${INDEX_HTML})

file(READ ${INDEX_HTML} BYTES HEX)
string(REGEX REPLACE "(..)" "0x\\1," BYTES ${BYTES})
file(CONFIGURE OUTPUT ${INDEX_CPP} CONTENT "#include <cstddef>
extern const unsigned char kIndexHtml[] = {@BYTES@};
extern const std::size_t kIndexHtmlSize = sizeof(kIndexHtml);
" @ONLY)

add_library(app STATIC
    src/app.cpp
    src/error_text.cpp
    src/json.cpp
    src/scan_task.cpp
    src/system_folders.cpp
    src/update_task.cpp
    src/window.cpp
    src/error_text.h
    src/json.h
    src/system_folders.h
    src/title_bar.h
    include/app/app.h
    include/app/scan_task.h
    include/app/update_task.h
    include/app/window.h
    ${INDEX_CPP}
)
target_include_directories(app
    PUBLIC  include
    PRIVATE src
)
target_link_libraries(app
    PUBLIC  core webview::core nlohmann_json::nlohmann_json
    PRIVATE nfd
)

if(APPLE)
    target_sources(app PRIVATE src/title_bar_mac.mm)
    target_link_libraries(app PRIVATE "-framework AppKit")
endif()
