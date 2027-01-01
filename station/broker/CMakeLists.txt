add_subdirectory(module)

set(APPLICATION_VERSION 0.1.0)
add_application(APPLICATION_NAME broker ${APPLICATION_VERSION})

set(GENERATED_SOURCES_PATH "${CMAKE_CURRENT_BINARY_DIR}/generated")
set(GENERATED_METADATA_FILENAME Metadata.cc)
configure_file(
        "${CMAKE_CURRENT_SOURCE_DIR}/${GENERATED_METADATA_FILENAME}.cmake.in"
        "${GENERATED_SOURCES_PATH}/${GENERATED_METADATA_FILENAME}"
)
target_sources(
        ${APPLICATION_NAME}
        PRIVATE FILE_SET CXX_MODULES
        BASE_DIRS ${GENERATED_SOURCES_PATH}
        FILES
        "${GENERATED_SOURCES_PATH}/${GENERATED_METADATA_FILENAME}"
)

target_link_libraries(
        ${APPLICATION_NAME} PUBLIC
        ${CMAKE_PROJECT_NAME}::broker.module
        ${CMAKE_PROJECT_NAME}::messages
        stdc++exp
)

file(
        MAKE_DIRECTORY
        "${CMAKE_SOURCE_DIR}/storage/session"
        "${CMAKE_SOURCE_DIR}/storage/system"
        "${CMAKE_CURRENT_BINARY_DIR}/.config"
        "${CMAKE_CURRENT_BINARY_DIR}/etc"
)
file(
        COPY_FILE
        "${CMAKE_CURRENT_SOURCE_DIR}/config.local.txtpb"
        "${CMAKE_SOURCE_DIR}/storage/system/config.txtpb"
        ONLY_IF_DIFFERENT
)
add_custom_command(
        TARGET ${APPLICATION_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E create_symlink
        "${CMAKE_SOURCE_DIR}/storage/session"
        ".config/${APPLICATION_NAME}"
)
add_custom_command(
        TARGET ${APPLICATION_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E create_symlink
        "${CMAKE_SOURCE_DIR}/storage/system"
        "etc/${APPLICATION_NAME}"
)

include(CMakeInstall.cmake)