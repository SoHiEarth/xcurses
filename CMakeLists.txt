cmake_minimum_required(VERSION 3.10)
project(xcurses VERSION 1.0.0 LANGUAGES CXX)

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)

if(UNIX)
    find_package(Curses REQUIRED)

    add_library(xcurses INTERFACE)
    add_library(xcurses::xcurses ALIAS xcurses)

    target_include_directories(xcurses INTERFACE
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
        ${CURSES_INCLUDE_DIRS}
    )

    target_link_libraries(xcurses INTERFACE
        ${CURSES_LIBRARIES}
    )

    target_compile_features(xcurses INTERFACE cxx_std_17)

else()
    add_library(xcurses
        src/xcurses.cc
    )

    add_library(xcurses::xcurses ALIAS xcurses)

    target_include_directories(xcurses PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
    )

    target_compile_features(xcurses PUBLIC cxx_std_17)
endif()

install(TARGETS xcurses EXPORT xcursesTargets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(DIRECTORY include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)

install(EXPORT xcursesTargets
    FILE xcursesTargets.cmake
    NAMESPACE xcurses::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/xcurses
)

configure_package_config_file(
    ${CMAKE_CURRENT_SOURCE_DIR}/cmake/xcursesConfig.cmake.in
    ${CMAKE_CURRENT_BINARY_DIR}/xcursesConfig.cmake
    INSTALL_DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/xcurses
)

write_basic_package_version_file(
    ${CMAKE_CURRENT_BINARY_DIR}/xcursesConfigVersion.cmake
    VERSION ${PROJECT_VERSION}
    COMPATIBILITY AnyNewerVersion
)

install(FILES
    ${CMAKE_CURRENT_BINARY_DIR}/xcursesConfig.cmake
    ${CMAKE_CURRENT_BINARY_DIR}/xcursesConfigVersion.cmake
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/xcurses
)
