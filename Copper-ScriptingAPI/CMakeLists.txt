set(COPPER_DOTNET_VERSION net8.0)

set(SCRIPT_API_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/Source)
set(OUTPUT_PATH ${PROJECT_SOURCE_DIR}/Build/${BUILD_NAME}/Copper-ScriptingAPI)
set(SCRIPT_API_CSPROJ ${CMAKE_CURRENT_BINARY_DIR}/Copper-ScriptingAPI.csproj)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Copper-ScriptingAPI.csproj.in ${SCRIPT_API_CSPROJ} @ONLY)

if (CMAKE_GENERATOR MATCHES "Visual Studio")
    include_external_msproject(Copper-ScriptingAPI ${SCRIPT_API_CSPROJ} TYPE FAE04EC0-301F-11D3-BF4B-00C04F79EFBC Platform "Any CPU")
else ()
    find_program(DOTNET_EXECUTABLE dotnet REQUIRED)

    add_custom_target(Copper-ScriptingAPI ALL COMMAND ${DOTNET_EXECUTABLE} build ${SCRIPT_API_CSPROJ} -c ${CMAKE_BUILD_TYPE} --nologo VERBATIM)
endif()
