cmake_minimum_required(VERSION 3.28)
set(CMAKE_OSX_DEPLOYMENT_TARGET 13.0 CACHE STRING "")
project(CourseWork)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MSVC)
    add_compile_options($<$<COMPILE_LANGUAGE:CXX>:/utf-8> $<$<COMPILE_LANGUAGE:CXX>:/bigobj>)
    add_compile_definitions(NOMINMAX)

    # чтобы на чужом компьютере не требовался Visual C++ Redistributable
    set(CMAKE_POLICY_DEFAULT_CMP0091 NEW)
    set(CMAKE_MSVC_RUNTIME_LIBRARY MultiThreaded$<$<CONFIG:Debug>:Debug>)
endif()

include(FetchContent)

FetchContent_Declare(sqlite_orm
        GIT_REPOSITORY https://github.com/fnc12/sqlite_orm.git
        GIT_TAG        v1.9.1
        GIT_SHALLOW    TRUE
        SYSTEM
)
FetchContent_MakeAvailable(sqlite_orm)

FetchContent_Declare(sodium
        GIT_REPOSITORY https://github.com/robinlinden/libsodium-cmake.git
        GIT_TAG        9b2848dfc1b917a9410f0de9d81059b26cbfaa8d
        SYSTEM
)
set(SODIUM_DISABLE_TESTS ON)
FetchContent_MakeAvailable(sodium)

FetchContent_Declare(json
        URL https://github.com/nlohmann/json/releases/download/v3.12.0/json.tar.xz
        INACTIVITY_TIMEOUT 30
        SYSTEM
)
FetchContent_MakeAvailable(json)

FetchContent_Declare(webview
        GIT_REPOSITORY https://github.com/webview/webview.git
        GIT_TAG        0.12.0
        GIT_SHALLOW    TRUE
        SYSTEM
)
FetchContent_Declare(nfd
        GIT_REPOSITORY https://github.com/btzy/nativefiledialog-extended.git
        GIT_TAG        v1.4.1
        GIT_SHALLOW    TRUE
        SYSTEM
)
FetchContent_MakeAvailable(webview nfd)

add_subdirectory(libs/engine)
add_subdirectory(libs/database)
add_subdirectory(libs/core)
add_subdirectory(libs/app)

# базу подписывает только автор, поэтому утилита нужна только на macOS
if(APPLE)
    add_subdirectory(tools/sign-tool)
endif()

add_executable(CourseWork main.cpp)
target_link_libraries(CourseWork PRIVATE app)

set_target_properties(CourseWork PROPERTIES OUTPUT_NAME DLYB)

if(APPLE)
    # с DLYB.app в Dock видно имя и иконку
    set(ICON ${CMAKE_SOURCE_DIR}/ui/icon.icns)

    set_target_properties(CourseWork PROPERTIES
            MACOSX_BUNDLE TRUE
            MACOSX_BUNDLE_BUNDLE_NAME DLYB
            MACOSX_BUNDLE_GUI_IDENTIFIER com.dlyb.app
            MACOSX_BUNDLE_SHORT_VERSION_STRING 0.1.0
            MACOSX_BUNDLE_BUNDLE_VERSION 0.1.0
    )

    if(EXISTS ${ICON})
        target_sources(CourseWork PRIVATE ${ICON})
        set_source_files_properties(${ICON} PROPERTIES MACOSX_PACKAGE_LOCATION Resources)
        set_target_properties(CourseWork PROPERTIES MACOSX_BUNDLE_ICON_FILE icon.icns)
    endif()
elseif(WIN32)
    set(ICON ${CMAKE_SOURCE_DIR}/ui/icon.ico)

    target_sources(CourseWork PRIVATE platform/windows/app.manifest)

    # без чёрного окна консоли
    set_target_properties(CourseWork PROPERTIES WIN32_EXECUTABLE TRUE)
    target_link_options(CourseWork PRIVATE /ENTRY:mainCRTStartup)

    if(EXISTS ${ICON})
        file(WRITE ${CMAKE_BINARY_DIR}/icon.rc "1 ICON \"${ICON}\"\n")
        target_sources(CourseWork PRIVATE ${CMAKE_BINARY_DIR}/icon.rc)
    endif()
endif()

# готовый архив: cpack --config build/CPackConfig.cmake
install(TARGETS CourseWork COMPONENT app BUNDLE DESTINATION . RUNTIME DESTINATION .)

if(APPLE)
    # без подписи macOS не запустит программу на Apple Silicon
    install(CODE [[execute_process(
            COMMAND codesign --force --deep --sign - "$ENV{DESTDIR}${CMAKE_INSTALL_PREFIX}/DLYB.app"
            COMMAND_ERROR_IS_FATAL ANY
    )]] COMPONENT app)
endif()

set(CPACK_GENERATOR ZIP)
set(CPACK_ARCHIVE_COMPONENT_INSTALL ON)
set(CPACK_COMPONENTS_ALL app)
set(CPACK_COMPONENTS_GROUPING ALL_COMPONENTS_IN_ONE)
include(CPack)
