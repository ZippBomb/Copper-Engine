cmake_minimum_required(VERSION 3.26)

project(Copper-Engine VERSION $ENV{COPPER_VERSION} LANGUAGES CXX C)
message(STATUS "Building Copper-Engine $ENV{COPPER_VERSION} (${CMAKE_BUILD_TYPE})")

# Base config

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

list(APPEND BASE_DEFINES CU_CMAKE INCLUDE_GLM)

# OS
if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(SYSTEM linux)
    list(APPEND BASE_DEFINES CU_LINUX)
elseif (CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(SYSTEM windows)
    list(APPEND BASE_DEFINES CU_WINDOWS)
endif ()

# Configuration
if (${CMAKE_BUILD_TYPE} STREQUAL "Debug")
    list(APPEND BASE_DEFINES CU_DEBUG CU_LOG_STATUS)
elseif (${CMAKE_BUILD_TYPE} STREQUAL "Release")
    list(APPEND BASE_DEFINES CU_RELEASE)
endif ()

set(BUILD_NAME ${SYSTEM}-x86_64-${CMAKE_BUILD_TYPE})

# Projects

add_subdirectory(Copper-Engine)
add_subdirectory(Copper-Editor)
add_subdirectory(Copper-ScriptingAPI)
add_subdirectory(Copper-Launcher)

add_subdirectory(Copper-APIBinder)

# Install

install(TARGETS Copper-Editor Copper-Launcher RUNTIME DESTINATION bin)

install(DIRECTORY Copper-Editor/assets Copper-Editor/lib Copper-Editor/util DESTINATION share/copper-editor)
install(FILES Copper-Editor/imgui.ini DESTINATION share/copper-editor)

install(DIRECTORY Copper-Launcher/assets DESTINATION share/copper-launcher)
install(FILES Copper-Launcher/imgui.ini DESTINATION share/copper-launcher)
