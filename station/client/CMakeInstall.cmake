include("${CMAKE_SOURCE_DIR}/CMakeInstall.cmake")

get_target_property(common_VERSION ${CMAKE_PROJECT_NAME}::common VERSION)
string(REPLACE "." ";" version_list "${common_VERSION}")
list(GET version_list 0 common_VERSION_MAJOR)
list(GET version_list 1 common_VERSION_MINOR)

get_target_property(contract_VERSION ${CMAKE_PROJECT_NAME}::contract VERSION)
string(REPLACE "." ";" version_list "${contract_VERSION}")
list(GET version_list 0 contract_VERSION_MAJOR)
list(GET version_list 1 contract_VERSION_MINOR)

get_target_property(dbus_VERSION ${CMAKE_PROJECT_NAME}::dbus VERSION)
string(REPLACE "." ";" version_list "${dbus_VERSION}")
list(GET version_list 0 dbus_VERSION_MAJOR)
list(GET version_list 1 dbus_VERSION_MINOR)

get_target_property(client_VERSION ${CMAKE_PROJECT_NAME}::client VERSION)
string(REPLACE "." ";" version_list "${client_VERSION}")
list(GET version_list 0 client_VERSION_MAJOR)
list(GET version_list 1 client_VERSION_MINOR)

configure_file(
        "config.cmake.in"
        "${CMAKE_PROJECT_NAME}-config.cmake"
)
write_basic_package_version_file(
        "${CMAKE_PROJECT_NAME}-config-version.cmake"
        COMPATIBILITY SemanticVersion
)
install(
        FILES
        "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}-config.cmake"
        "${CMAKE_CURRENT_BINARY_DIR}/${CMAKE_PROJECT_NAME}-config-version.cmake"
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/cmake/${CMAKE_PROJECT_NAME}-${CMAKE_PROJECT_VERSION_MAJOR}.${CMAKE_PROJECT_VERSION_MINOR}.${CMAKE_PROJECT_VERSION_PATCH}"
)