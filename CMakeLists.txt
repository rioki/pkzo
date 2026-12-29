cmake_minimum_required(VERSION 4.2)
project(pkzo VERSION 0.2.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(BUILD_SHARED_LIBS "Build shared libraries" ON)

find_package(glm CONFIG REQUIRED)
find_package(SDL3 CONFIG REQUIRED)
find_package(magic_enum CONFIG REQUIRED)

find_path(RSIG_INCLUDE_DIRS "rsig/rsig.h" REQUIRED)
find_path(TINYFORMAT_INCLUDE_DIRS "tinyformat.h" REQUIRED)

include(CTest)

# pkzo library
set(PKZO_HEADERS
    "${CMAKE_CURRENT_BINARY_DIR}/pkzo/config.h"
    pkzo/dialogs.h
    pkzo/Display.h
    pkzo/events.h
    pkzo/Keyboard.h
    pkzo/Mouse.h
    pkzo/Texture.h
    pkzo/Window.h
)

add_library(pkzo
    pkzo/Display.cpp
    pkzo/enums.cpp
    pkzo/events.cpp
    pkzo/GlContext.cpp
    pkzo/Keyboard.cpp
    pkzo/Mouse.cpp
    pkzo/SdlSentry.cpp
    pkzo/Window.cpp
)
add_library(pkzo::pkzo ALIAS pkzo)
get_target_property(PKZO_LIBRARY_TYPE pkzo TYPE)
set(PKZO_STATIC OFF)
if(PKZO_LIBRARY_TYPE STREQUAL "STATIC_LIBRARY")
    set(PKZO_STATIC ON)
endif()
configure_file(pkzo/config.h.in pkzo/config.h @ONLY)

target_compile_features(pkzo PUBLIC cxx_std_23)
target_include_directories(pkzo PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}>
    $<INSTALL_INTERFACE:include>
)
target_compile_definitions(pkzo PRIVATE PKZO_BUILD)
target_link_libraries(pkzo PUBLIC glm::glm SDL3::SDL3 magic_enum::magic_enum)
set_target_properties(pkzo PROPERTIES PUBLIC_HEADER "${PKZO_HEADERS}")

# pkzo test
if(BUILD_TESTING)
    find_package(GTest CONFIG REQUIRED)
    include(GoogleTest)

    add_executable(pkzo-test
        pkzo-test/test_display.cpp
        pkzo-test/test_events.cpp
        pkzo-test/test_gl_context.cpp
        pkzo-test/test_keyboard.cpp
        pkzo-test/test_mouse.cpp
        pkzo-test/test_window.cpp
    )
    target_link_libraries(pkzo-test PRIVATE
        pkzo
        GTest::gtest_main
    )
    target_compile_definitions(pkzo-test PRIVATE TEST_ROOT="${CMAKE_CURRENT_SOURCE_DIR}/pkzo-test")
    gtest_discover_tests(pkzo-test)
endif()

# install
install(
  TARGETS pkzo
  EXPORT pkzoTargets
  RUNTIME DESTINATION bin
  LIBRARY DESTINATION lib
  ARCHIVE DESTINATION lib
  PUBLIC_HEADER DESTINATION include/pkzo
)

include(CMakePackageConfigHelpers)
write_basic_package_version_file("${PROJECT_BINARY_DIR}/pkzoConfigVersion.cmake"
                                 COMPATIBILITY SameMajorVersion)

configure_package_config_file(${PROJECT_SOURCE_DIR}/pkzoConfig.cmake.in
                                pkzoConfig.cmake
                                INSTALL_DESTINATION share/pkzo)

install(FILES
        "${PROJECT_BINARY_DIR}/pkzoConfig.cmake"
        "${PROJECT_BINARY_DIR}/pkzoConfigVersion.cmake"
        DESTINATION share/pkzo
)

install(EXPORT pkzoTargets
        NAMESPACE pkzo::
        DESTINATION share/pkzo
)
