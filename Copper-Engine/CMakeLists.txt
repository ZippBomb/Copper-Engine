message(STATUS "")
message(STATUS "BUILDING Copper-Engine")

list(APPEND defines ${BASE_DEFINES} CU_ENGINE)

# Core

add_library(Copper-Engine STATIC)

# Source files

add_subdirectory(src/Engine/Core)

# Target config

set_target_properties(Copper-Engine PROPERTIES ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/Build/${BUILD_NAME}/Copper-Engine")

target_include_directories(Copper-Engine PRIVATE src)
target_compile_definitions(Copper-Engine PRIVATE ${defines})
