target_sources(Copper-Engine PRIVATE ScriptingEngine.cpp Assembly.cpp Script.cpp InternalCalls.cpp MonoUtils.cpp ManagedReferences.cpp Classes.cpp Field.cpp)

add_subdirectory(InternalCalls/Editor)
add_subdirectory(InternalCalls/Math)
add_subdirectory(InternalCalls/Core)
add_subdirectory(InternalCalls/Input)
add_subdirectory(InternalCalls/Components)
add_subdirectory(InternalCalls/Physics)
add_subdirectory(InternalCalls/Renderer)
