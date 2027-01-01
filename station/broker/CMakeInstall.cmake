include(GNUInstallDirs)
configure_file(
        "service.cmake.in"
        "${APPLICATION_NAME}.service"
)
install(
        TARGETS ${APPLICATION_NAME}
        RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
install(
        FILES "${CMAKE_CURRENT_SOURCE_DIR}/config.install.txtpb"
        DESTINATION "${CMAKE_INSTALL_SYSCONFDIR}/${APPLICATION_NAME}"
        RENAME "config.txtpb"
)
install(
        DIRECTORY
        DESTINATION "${CMAKE_INSTALL_SYSCONFDIR}/${APPLICATION_NAME}/units"
)
install(
        FILES
        "${CMAKE_CURRENT_BINARY_DIR}/${APPLICATION_NAME}.service"
        DESTINATION "${CMAKE_INSTALL_LIBDIR}/systemd/user"
)