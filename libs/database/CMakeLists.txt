add_library(database STATIC
    src/database.cpp
    src/signature_database.cpp
    src/app_database.cpp
    src/repository/signature_repository.cpp
    src/repository/hash_signature_repository.cpp
    src/repository/scan_repository.cpp
    src/repository/quarantine_repository.cpp
    src/repository/settings_repository.cpp
    src/signature_schema.h
    src/app_schema.h
        include/database/entity/signature_db_metadata.h
)
target_include_directories(database
    PUBLIC  include
    PRIVATE src
)
target_link_libraries(database PRIVATE sqlite_orm::sqlite_orm)