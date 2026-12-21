find_package(CURL REQUIRED)

add_library(core STATIC
    src/core.cpp
    src/download.cpp
    src/download.h
    src/file_walker.cpp
    src/quarantine.cpp
    src/updater.cpp
    include/core/core.h
    include/core/file_walker.h
    include/core/quarantine.h
    include/core/updater.h
)
target_include_directories(core
    PUBLIC  include
    PRIVATE src
)
target_link_libraries(core
    PUBLIC  engine database
    PRIVATE CURL::libcurl
)
