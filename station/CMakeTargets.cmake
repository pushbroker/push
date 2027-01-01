function(add_application APPLICATION_NAME ARTIFACT_NAME TARGET_VERSION)
    set(${APPLICATION_NAME} "${CMAKE_PROJECT_NAME}.${ARTIFACT_NAME}")

    add_executable(${APPLICATION_NAME} Main.cpp)
    set_target_properties(
            ${APPLICATION_NAME} PROPERTIES
            VERSION ${TARGET_VERSION}
    )

    return(PROPAGATE APPLICATION_NAME)
endfunction()

function(add_shared_library LIBRARY_NAME LIBRARY_TEST_NAME ARTIFACT_NAME TARGET_VERSION)
    set(${LIBRARY_NAME} "${CMAKE_PROJECT_NAME}.${ARTIFACT_NAME}")
    set(SOURCES_DIR "${CMAKE_CURRENT_LIST_DIR}/src")

    add_library(${LIBRARY_NAME} SHARED)
    add_library(${CMAKE_PROJECT_NAME}::${ARTIFACT_NAME} ALIAS ${LIBRARY_NAME})

    set_target_properties(
            ${LIBRARY_NAME} PROPERTIES
            VERSION ${TARGET_VERSION}
            SOVERSION ${CMAKE_PROJECT_VERSION_MAJOR}.${CMAKE_PROJECT_VERSION_MINOR}
            EXPORT_NAME "${CMAKE_PROJECT_NAME}::${ARTIFACT_NAME}"
    )

    file(
            GLOB_RECURSE TARGET_MODULE_FILES
            CONFIGURE_DEPENDS
            "${SOURCES_DIR}/*.cc"
    )
    file(
            GLOB_RECURSE TARGET_INTERFACE_FILES
            CONFIGURE_DEPENDS
            "${SOURCES_DIR}/*.ixx"
    )
    file(
            GLOB_RECURSE TARGET_IMPLEMENTATION_FILES
            CONFIGURE_DEPENDS
            "${SOURCES_DIR}/*.cpp"
    )
    target_sources(
            ${LIBRARY_NAME}
            PUBLIC FILE_SET CXX_MODULES BASE_DIRS src FILES ${TARGET_INTERFACE_FILES}
            PRIVATE FILE_SET module_files TYPE CXX_MODULES FILES ${TARGET_MODULE_FILES}
            PRIVATE ${TARGET_IMPLEMENTATION_FILES}
    )

    add_library_test(LIBRARY_TEST_NAME ${LIBRARY_NAME})

    return(PROPAGATE LIBRARY_NAME LIBRARY_TEST_NAME)
endfunction()

function(add_object_library LIBRARY_NAME LIBRARY_TEST_NAME ARTIFACT_NAME)
    set(${LIBRARY_NAME} "${CMAKE_PROJECT_NAME}.${ARTIFACT_NAME}")
    set(SOURCES_DIR "${CMAKE_CURRENT_LIST_DIR}/src")

    add_library(${LIBRARY_NAME} OBJECT)
    add_library(${CMAKE_PROJECT_NAME}::${ARTIFACT_NAME} ALIAS ${LIBRARY_NAME})

    file(
            GLOB_RECURSE TARGET_MODULE_FILES
            CONFIGURE_DEPENDS
            "${SOURCES_DIR}/*.cc"
    )
    file(
            GLOB_RECURSE TARGET_INTERFACE_FILES
            CONFIGURE_DEPENDS
            "${SOURCES_DIR}/*.ixx"
    )
    file(
            GLOB_RECURSE TARGET_IMPLEMENTATION_FILES
            CONFIGURE_DEPENDS
            "${SOURCES_DIR}/*.cpp"
    )
    target_sources(
            ${LIBRARY_NAME}
            PUBLIC FILE_SET CXX_MODULES FILES ${TARGET_INTERFACE_FILES}
            PUBLIC FILE_SET CXX_MODULES FILES ${TARGET_MODULE_FILES}
            PRIVATE ${TARGET_IMPLEMENTATION_FILES}
    )

    add_library_test(LIBRARY_TEST_NAME ${LIBRARY_NAME})

    return(PROPAGATE LIBRARY_NAME LIBRARY_TEST_NAME)
endfunction()

function(add_library_test LIBRARY_TEST_NAME LIBRARY_NAME)
    if (NOT BUILD_TESTING)
        return()
    endif ()

    set(${LIBRARY_TEST_NAME} "${LIBRARY_NAME}.test")
    set(SOURCES_DIR "${CMAKE_CURRENT_LIST_DIR}/test")

    add_executable(${LIBRARY_TEST_NAME})
    add_test(
            NAME ${LIBRARY_NAME}
            COMMAND ${LIBRARY_TEST_NAME}
    )

    file(
            GLOB_RECURSE TARGET_MODULE_FILES
            CONFIGURE_DEPENDS
            "${SOURCES_DIR}/*.cc"
    )
    file(
            GLOB_RECURSE TARGET_IMPLEMENTATION_FILES
            CONFIGURE_DEPENDS
            "${SOURCES_DIR}/*.cpp"
    )
    target_sources(
            ${LIBRARY_TEST_NAME}
            PRIVATE FILE_SET CXX_MODULES FILES ${TARGET_MODULE_FILES}
            PRIVATE ${TARGET_IMPLEMENTATION_FILES}
    )

    target_link_libraries(
            ${LIBRARY_TEST_NAME} PRIVATE
            ${LIBRARY_NAME}
            GTest::gtest_main
    )

    return(PROPAGATE LIBRARY_TEST_NAME)
endfunction()