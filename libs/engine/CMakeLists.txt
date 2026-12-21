add_library(engine STATIC
    src/file.cpp
    src/pattern.cpp
    src/scanner.cpp
    src/sha256.cpp
    src/verify.cpp
    include/engine/file.h
    include/engine/pattern.h
    include/engine/scanner.h
    include/engine/sha256.h
    include/engine/signature.h
    include/engine/verify.h
)
target_include_directories(engine
    PUBLIC  include
    PRIVATE src
)
target_link_libraries(engine PRIVATE sodium)
