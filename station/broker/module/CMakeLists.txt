add_object_library(LIBRARY_NAME LIBRARY_TEST_NAME broker.module)

set(GENERATED_SOURCES_PATH "${CMAKE_CURRENT_BINARY_DIR}/generated")
protobuf_generate(
        TARGET ${LIBRARY_NAME}
        PROTOC_OUT_DIR generated
        APPEND_PATH
        PROTOS proto/configs.proto
)
target_include_directories(
        ${LIBRARY_NAME} PUBLIC
        ${GENERATED_SOURCES_PATH}
)

target_link_libraries(
        ${LIBRARY_NAME} PUBLIC
        ${CMAKE_PROJECT_NAME}::dbus
        ${CMAKE_PROJECT_NAME}::messages
        CURL::libcurl
        OpenSSL::Crypto
)

if (BUILD_TESTING)
    target_link_libraries(
            ${LIBRARY_TEST_NAME} PUBLIC
            ${CMAKE_PROJECT_NAME}::messages
    )
endif ()