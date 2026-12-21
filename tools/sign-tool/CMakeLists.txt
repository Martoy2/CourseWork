add_executable(sign-tool
    src/main.cpp
    src/keys.cpp
    src/builder.cpp
    src/keys.h
    src/builder.h
)
target_link_libraries(sign-tool PRIVATE engine database sodium nlohmann_json::nlohmann_json)
