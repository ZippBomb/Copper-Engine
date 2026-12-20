target_sources(Copper-Engine PRIVATE Args.cpp Engine.cpp Log.cpp UUID.cpp UUID_SSE4.cpp UUID_AVX2.cpp SignalHandler.cpp)

set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/UUID.cpp TARGET_DIRECTORY Copper-Engine PROPERTIES SKIP_PRECOMPILE_HEADERS ON)
set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/UUID_SSE4.cpp TARGET_DIRECTORY Copper-Engine
    PROPERTIES COMPILE_OPTIONS "-msse4.1" SKIP_PRECOMPILE_HEADERS ON)
set_source_files_properties(${CMAKE_CURRENT_SOURCE_DIR}/UUID_AVX2.cpp TARGET_DIRECTORY Copper-Engine
    PROPERTIES COMPILE_OPTIONS "-mavx2" SKIP_PRECOMPILE_HEADERS ON)
