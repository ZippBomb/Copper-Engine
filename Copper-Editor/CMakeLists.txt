message(STATUS "")
message(STATUS "BUILDING Copper-Editor")

list(APPEND defines ${BASE_DEFINES} CU_EDITOR)

list(APPEND includeDirs ${PROJECT_SOURCE_DIR}/Copper-Engine/src)

# Core

add_executable(Copper-Editor)

# Source files

add_subdirectory(src/Core)

# Target config

set_target_properties(Copper-Editor PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/Build/${BUILD_NAME}/Copper-Editor")

target_include_directories(Copper-Editor PRIVATE src ${includeDirs})
target_compile_definitions(Copper-Editor PRIVATE ${defines})
target_link_libraries(Copper-Editor PRIVATE Copper-Engine)
