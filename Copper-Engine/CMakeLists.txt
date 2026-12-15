message(STATUS "")
message(STATUS "BUILDING Copper-Engine")

list(APPEND defines ${BASE_DEFINES} CU_ENGINE)

list(APPEND includeDirs lib/spdlog lib/glfw/include lib/GLAD/include lib/GLM/include)

# Core

add_library(Copper-Engine STATIC)

# Source files

add_subdirectory(src/Engine/Core)
add_subdirectory(src/Engine/Renderer)
add_subdirectory(src/Engine/Utilities)

# NOTE: Temporary for the time being, until we support more platforms
add_subdirectory(src/Platform/GLFW)
add_subdirectory(src/Platform/OpenGL)

# Target config

set_target_properties(Copper-Engine PROPERTIES ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/Build/${BUILD_NAME}/Copper-Engine")

target_include_directories(Copper-Engine PRIVATE src ${includeDirs})
target_compile_definitions(Copper-Engine PRIVATE ${defines})

# Libraries

set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)

add_subdirectory(lib/glfw)
add_subdirectory(lib/GLAD)

target_link_libraries(Copper-Engine PRIVATE glfw GLAD)
