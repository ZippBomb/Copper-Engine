message(STATUS "")
message(STATUS "BUILDING Copper-Editor")

list(APPEND DEFINES ${BASE_DEFINES} CU_EDITOR)

list(APPEND INCLUDE_DIRS src ${PROJECT_SOURCE_DIR}/Copper-Engine/src ${PROJECT_BINARY_DIR}/Copper-Engine/src)

# TODO: These libraries could maybe be made public in Copper-Engine so that we get them by just linking against it
list(APPEND INCLUDE_DIRS ${PROJECT_SOURCE_DIR}/Copper-Engine/lib/spdlog ${PROJECT_SOURCE_DIR}/Copper-Engine/lib/ImGui
    ${PROJECT_SOURCE_DIR}/Copper-Engine/lib/ImGuizmo ${PROJECT_SOURCE_DIR}/Copper-Engine/lib/Copper-Math ${PROJECT_SOURCE_DIR}/Copper-Engine/lib/GLM/include
    ${PROJECT_SOURCE_DIR}/Copper-Engine/lib/yaml-cpp/include ${PROJECT_SOURCE_DIR}/Copper-Engine/lib/assimp/include)


# Core

add_executable(Copper-Editor)

# Source Files

add_subdirectory(src/Core)
add_subdirectory(src/Assets)
add_subdirectory(src/Panels)
add_subdirectory(src/Projects)
add_subdirectory(src/UI)
add_subdirectory(src/Viewport)

# Target config

set_target_properties(Copper-Editor PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/Build/${BUILD_NAME}/Copper-Editor")

target_include_directories(Copper-Editor PRIVATE ${INCLUDE_DIRS})
target_compile_definitions(Copper-Editor PRIVATE ${DEFINES})

# Libaries

# TODO: Move PhysX to the engine

target_link_directories(Copper-Editor PRIVATE bin/PhysX/linux/${CMAKE_BUILD_TYPE})
target_link_libraries(Copper-Editor PRIVATE Copper-Engine -lz
                                            PhysXExtensions_static_64 PhysX_static_64 PhysXPvdSDK_static_64 PhysXCommon_static_64 PhysXFoundation_static_64)
