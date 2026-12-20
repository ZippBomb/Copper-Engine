target_sources(Copper-Engine PRIVATE ImGui.cpp)

set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/ImGui.cpp ${CMAKE_SOURCE_DIR}/Copper-Engine/lib/ImGuizmo/ImGuizmo/ImGuizmo.cpp
    TARGET_DIRECTORY Copper-Engine  PROPERTIES INCLUDE_DIRECTORIES ${CMAKE_SOURCE_DIR}/Copper-Engine/lib/ImGui/ImGui)
