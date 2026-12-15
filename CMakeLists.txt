cmake_minimum_required(VERSION 3.26)

project(Copper-Engine VERSION 0.1 LANGUAGES CXX C)
message(STATUS "Building Copper-Engine (${CMAKE_BUILD_TYPE})")

# Base config

set(CMAKE_CXX_STANDARD 17)

list(APPEND BASE_DEFINES CU_CMAKE)

if (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    set(SYSTEM linux)
    list(APPEND BASE_DEFINES CU_LINUX)
elseif (CMAKE_SYSTEM_NAME STREQUAL "Windows")
    set(SYSTEM windows)
    list(APPEND BASE_DEFINES CU_WINDOWS)
endif ()

if (${CMAKE_BUILD_TYPE} STREQUAL "Debug")
    list(APPEND BASE_DEFINES CU_DEBUG)
elseif (${CMAKE_BUILD_TYPE} STREQUAL "Release")
    list(APPEND BASE_DEFINES CU_RELEASE)
endif ()

set(BUILD_NAME ${SYSTEM}-x86_64-${CMAKE_BUILD_TYPE})

# Projects

add_subdirectory(Copper-Engine)
add_subdirectory(Copper-Editor)
