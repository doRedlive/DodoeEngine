set(TARGET_NAME DodoeRenderer)

file(GLOB RENDERER_SOURCES
        ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
        ${CMAKE_CURRENT_SOURCE_DIR}/*.h
)

add_executable(${TARGET_NAME} ${RENDERER_SOURCES})
set_target_properties(${TARGET_NAME} PROPERTIES
        FOLDER "Apps"
        VS_DEBUGGER_COMMAND "${BINARY_ROOT_DIR}/$<TARGET_FILE_NAME:${TARGET_NAME}>"
        VS_DEBUGGER_WORKING_DIRECTORY "${BINARY_ROOT_DIR}"
)
source_group(TREE ${CMAKE_CURRENT_SOURCE_DIR} FILES ${RENDERER_SOURCES})

target_link_libraries(${TARGET_NAME}
        PRIVATE DodoeRuntime
        PRIVATE DodoeNewDelete
)

target_include_directories(${TARGET_NAME}
        PRIVATE
                ${ENGINE_ROOT_DIR}/src
                ${CMAKE_CURRENT_SOURCE_DIR}
)

set(POST_BUILD_COMMANDS
        COMMAND ${CMAKE_COMMAND} -E make_directory "${BINARY_ROOT_DIR}"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:${TARGET_NAME}>" "${BINARY_ROOT_DIR}/$<TARGET_FILE_NAME:${TARGET_NAME}>"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_PDB_FILE:${TARGET_NAME}>" "${BINARY_ROOT_DIR}/$<TARGET_PDB_FILE_NAME:${TARGET_NAME}>"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_FILE:DodoeRuntime>" "${BINARY_ROOT_DIR}/"
        COMMAND ${CMAKE_COMMAND} -E copy_if_different "$<TARGET_PDB_FILE:DodoeRuntime>" "${BINARY_ROOT_DIR}/"
        COMMAND ${CMAKE_COMMAND} -E copy_directory "${ENGINE_ROOT_DIR}/res" "${BINARY_ROOT_DIR}/engine/res"
)

add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
        ${POST_BUILD_COMMANDS}
)
