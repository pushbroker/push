set(ARTIFACT_NAME dbus)
set(LIBRARY_VERSION 0.1.0)

add_shared_library(LIBRARY_NAME LIBRARY_TEST_NAME ${ARTIFACT_NAME} ${LIBRARY_VERSION})
target_include_directories(
        ${LIBRARY_NAME} PRIVATE
        ${DBus1_INCLUDE_DIRS}
)
target_link_libraries(
        ${LIBRARY_NAME} PUBLIC
        ${CMAKE_PROJECT_NAME}::common
        ${CMAKE_PROJECT_NAME}::contract
        cppism::stc
        cppism::logging
        dbus-1
)

include("${CMAKE_SOURCE_DIR}/CMakeInstall.cmake")