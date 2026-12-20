target_sources(Copper-Launcher PRIVATE Dialogs.cpp Entry.cpp LauncherApp.cpp PersistentData.cpp ProjectEntry.cpp ThemeEditor.cpp UI.cpp
    Window.cpp Utils.cpp CreateProjectWindow.cpp Fonts.cpp ProjectTemplate.cpp)

set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/UI.cpp TARGET_DIRECTORY Copper-Launcher PROPERTIES INCLUDE_DIRECTORIES ${CMAKE_SOURCE_DIR}/Copper-Engine/lib/ImGui/ImGui)
