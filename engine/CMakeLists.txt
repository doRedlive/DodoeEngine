set(ENGINE_ROOT_DIR "${CMAKE_CURRENT_SOURCE_DIR}")
include(${CMAKE_CURRENT_SOURCE_DIR}/scripts/cmake/DodoeCommon.cmake)

option(DODOE_EDITOR "Build the Cakery editor" ON)
option(DODOE_SCRIPTING "Enable C# scripting (scriptcore, GreenCake, nethost)" ON)
option(DODOE_CODEGEN "Run reflection/script codegen (DodoeParser + DodoePreCompile)" ON)

if(DODOE_EDITOR)
    set(DODOE_DEFAULT_MEMORY_GLOBAL_NEW_DELETE OFF)
else()
    set(DODOE_DEFAULT_MEMORY_GLOBAL_NEW_DELETE ON)
endif()
option(DODOE_MEMORY_GLOBAL_NEW_DELETE "Route global operator new/delete through the dodoe memory system (requires a process without foreign DLLs)" ${DODOE_DEFAULT_MEMORY_GLOBAL_NEW_DELETE})

add_subdirectory(external)

if(TARGET Tracy::TracyClient)
    add_library(DodoeProfiling INTERFACE)
    target_compile_definitions(DodoeProfiling INTERFACE
        $<$<OR:$<CONFIG:Debug>,$<CONFIG:RelWithDebInfo>>:DODOE_TRACY_ENABLED=1>
    )
    target_link_libraries(DodoeProfiling INTERFACE
        $<$<OR:$<CONFIG:Debug>,$<CONFIG:RelWithDebInfo>>:Tracy::TracyClient>
    )
endif()

add_subdirectory(res)

add_subdirectory(src/runtime)
if(DODOE_EDITOR)
	add_subdirectory(src/editor)
endif()
add_subdirectory(src/sandbox)
add_subdirectory(src/renderer)
if(DODOE_CODEGEN)
	add_subdirectory(src/metaparser)
endif()
if(DODOE_SCRIPTING)
	add_subdirectory(src/scriptcore)
endif()

if(TARGET shaders)
	add_dependencies(DodoeRuntime shaders)
endif()

if(DODOE_CODEGEN)
	set(CODEGEN_TARGET "DodoePreCompile")
	include(src/precompile/precompile.cmake)
	dodoe_set_folder("${CODEGEN_TARGET}" "Engine/Tools")

	add_dependencies(DodoeRuntime "${CODEGEN_TARGET}")
	add_dependencies("${CODEGEN_TARGET}" "DodoeParser")
endif()

if(TARGET GreenCakeBuild)
    add_dependencies(DodoeRuntime GreenCakeBuild)
endif()
