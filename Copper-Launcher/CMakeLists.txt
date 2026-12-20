message(STATUS "")
message(STATUS "BUILDING Copper-Launcher")

list(APPEND DEFINES ${BASE_DEFINES} CU_LAUNCHER)
# list(APPEND defines YAML_CPP_STATIC_DEFINE)

list(APPEND INCLUDE_DIRS ${PROJECT_SOURCE_DIR}/Copper-Engine/lib/GLFW/include ${PROJECT_SOURCE_DIR}/Copper-Engine/lib/GLAD/include
    ${PROJECT_SOURCE_DIR}/Copper-Engine/lib/yaml-cpp/include ${PROJECT_SOURCE_DIR}/Copper-Engine/lib/ImGui ${PROJECT_SOURCE_DIR}/Copper-Engine/lib/portable-file-dialogs)

# Core

add_executable(Copper-Launcher)
add_subdirectory(src)

# Target config 

set_target_properties(Copper-Launcher PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/Build/${BUILD_NAME}/Copper-Launcher")

target_include_directories(Copper-Launcher PRIVATE ${INCLUDE_DIRS})
target_compile_definitions(Copper-Launcher PRIVATE ${DEFINES})
target_compile_options(Copper-Launcher PRIVATE -Wformat -Wformat-security -Werror=format-security)

target_link_libraries(Copper-Launcher glfw GLAD ImGui yaml-cpp)
