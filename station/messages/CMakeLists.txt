add_object_library(LIBRARY_NAME LIBRARY_TEST_NAME "messages")

set(PROTO_FILES_DIR "${CMAKE_SOURCE_DIR}/../cloud/messages")
set(PROTO_FILES "")
file(MAKE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/proto")
foreach (source_proto_file IN ITEMS
        "${PROTO_FILES_DIR}/proto/primitives.proto"
        "${PROTO_FILES_DIR}/proto/common.proto"
        "${PROTO_FILES_DIR}/messages.gateway/proto/gateway.proto"
        "${PROTO_FILES_DIR}/messages.hub/proto/hub.proto"
        "${PROTO_FILES_DIR}/messages.session/proto/session.proto"
)
    cmake_path(GET source_proto_file FILENAME filename)
    set(proto_file "proto/${filename}")
    list(APPEND PROTO_FILES ${proto_file})
    if (EXISTS ${source_proto_file})
        file(CREATE_LINK ${source_proto_file} "${CMAKE_CURRENT_SOURCE_DIR}/${proto_file}")
    endif ()
endforeach ()
protobuf_generate(
        TARGET ${LIBRARY_NAME}
        PROTOC_OUT_DIR generated
        APPEND_PATH
        PROTOS ${PROTO_FILES}
)
target_include_directories(
        ${LIBRARY_NAME} PUBLIC
        "${CMAKE_CURRENT_BINARY_DIR}/generated"
)
target_link_libraries(
        ${LIBRARY_NAME} PUBLIC
        ${CMAKE_PROJECT_NAME}::common
        protobuf::libprotobuf
)