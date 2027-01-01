set(ARTIFACT_NAME client)
set(LIBRARY_VERSION 0.1.0)

add_shared_library(LIBRARY_NAME LIBRARY_TEST_NAME ${ARTIFACT_NAME} ${LIBRARY_VERSION})
target_link_libraries(
        ${LIBRARY_NAME} PUBLIC
        ${CMAKE_PROJECT_NAME}::dbus
)

include(CMakeInstall.cmake)