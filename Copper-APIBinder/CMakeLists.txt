message(STATUS "")
message(STATUS "BUILDING Copper-APIBinder")

list(APPEND INCLUDE_DIRS src ${PROJECT_SOURCE_DIR}/Copper-Engine/lib/mono/build/include/mono-2.0)

# Core

add_executable(Copper-APIBinder src/Init.cpp src/Main.cpp src/OutFile.cpp src/Utils.cpp)

# Target config

set_target_properties(Copper-APIBinder PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/Build/${BUILD_NAME}/Copper-APIBinder")

target_include_directories(Copper-APIBinder PRIVATE ${INCLUDE_DIRS})
target_compile_definitions(Copper-APIBinder PRIVATE ${BASE_DEFINES})

target_link_libraries(Copper-APIBinder PRIVATE PkgConfig::MONO)
