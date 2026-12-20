message(STATUS "")
message(STATUS "BUILDING Copper-Engine")

# TODO: The editor flag should not be here, it should only be present in a separate configuration
list(APPEND DEFINES ${BASE_DEFINES} CU_ENGINE CU_EDITOR)

list(APPEND INCLUDE_DIRS src ${PROJECT_BINARY_DIR}/Copper-Engine/src)
list(APPEND INCLUDE_DIRS lib/GLFW/include lib/GLAD/include lib/GLM/include lib/yaml-cpp/include lib/assimp/include lib/mono/include lib/PhysX/physx/include
                         lib/spdlog lib/ImGui lib/ImGuizmo lib/stb lib/Copper-Math lib/portable-file-dialogs lib/uuid)

# Core

add_library(Copper-Engine STATIC src/cupch.cpp lib/stb/stb/stb_image.cpp lib/ImGuizmo/ImGuizmo/ImGuizmo.cpp)

# Source files

add_subdirectory(src/Engine/Core)
add_subdirectory(src/Engine/Debug)
add_subdirectory(src/Engine/Filesystem)
add_subdirectory(src/Engine/Renderer)
add_subdirectory(src/Engine/UI)
add_subdirectory(src/Engine/Input)
add_subdirectory(src/Engine/Scene)
add_subdirectory(src/Engine/Components)
add_subdirectory(src/Engine/Scripting)
add_subdirectory(src/Engine/Physics)
add_subdirectory(src/Engine/Utilities)

if (SYSTEM STREQUAL "linux")
    add_subdirectory(src/Platform/Linux)
elseif (SYSTEM STREQUAL "windows")
    add_subdirectory(src/Platform/Windows)
endif ()

# NOTE: Temporary for the time being, until we support more platforms
add_subdirectory(src/Platform/GLFW)
add_subdirectory(src/Platform/OpenGL)

# Target config 

configure_file(src/Config.h.in src/Config.h)
target_precompile_headers(Copper-Engine PRIVATE ${PROJECT_SOURCE_DIR}/Copper-Engine/src/cupch.h)

set_target_properties(Copper-Engine PROPERTIES ARCHIVE_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/Build/${BUILD_NAME}/Copper-Engine")

target_include_directories(Copper-Engine PRIVATE src ${INCLUDE_DIRS})
target_compile_definitions(Copper-Engine PRIVATE ${DEFINES})

# Libraries

## GLFW
set(GLFW_INSTALL OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)

## Mono
set(ENV{PKG_CONFIG_PATH} "{PROJECT_SOURCE_DIR}/Copper-Engine/lib/mono/build/lib/pkgconfig:$ENV{PKG_CONFIG_PATH}")
find_package(PkgConfig REQUIRED)

pkg_check_modules(MONO REQUIRED IMPORTED_TARGET GLOBAL mono-2)

add_subdirectory(lib/GLFW)
add_subdirectory(lib/GLAD)
add_subdirectory(lib/ImGui)
add_subdirectory(lib/yaml-cpp)
add_subdirectory(lib/assimp)

target_link_libraries(Copper-Engine PRIVATE glfw GLAD ImGui yaml-cpp assimp PkgConfig::MONO)
