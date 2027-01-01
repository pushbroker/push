cmake_minimum_required(VERSION 4.5)

set(CMAKE_CXX_STANDARD 26)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

project(
        push
        VERSION 0.1.0
        LANGUAGES CXX
)
include(CMakeOptions.cmake)
include(CMakePackages.cmake)
include(CMakeTargets.cmake)
include(CPackSettings.cmake)

add_subdirectory(common)
add_subdirectory(contract)
add_subdirectory(dbus)
add_subdirectory(client)
add_subdirectory(messages)
add_subdirectory(broker)