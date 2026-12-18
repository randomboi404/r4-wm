cmake_minimum_required(VERSION 3.23)
project(r4-wm)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(XCB REQUIRED xcb xcb-cursor xcb-ewmh xcb-icccm xcb-keysyms)

add_executable(r4-wm
        src/window/window.cpp
        src/window/window.h
        src/layout/layout.c
        src/layout/layout.h
        src/workspace/workspace.cpp
        src/workspace/workspace.h
        src/keybinds/keybinds.cpp
        src/keybinds/keybinds.h)

target_sources(r4-wm
        PRIVATE
        src/r4.cpp
)

find_path(X11_KEYSYMDEF_DIR X11/keysymdef.h REQUIRED)
target_include_directories(r4-wm PRIVATE ${X11_KEYSYMDEF_DIR})

target_include_directories(r4-wm PRIVATE ${XCB_INCLUDE_DIRS})
target_link_libraries(r4-wm PRIVATE ${XCB_LIBRARIES})

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/run-xephyr.sh
        ${CMAKE_CURRENT_BINARY_DIR}/run-xephyr.sh @ONLY)

add_custom_target(run-xephyr
        COMMAND bash ${CMAKE_CURRENT_BINARY_DIR}/run-xephyr.sh $<TARGET_FILE:r4-wm>
        DEPENDS r4-wm
)