cmake_minimum_required(VERSION 3.23)
project(r4-wm)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(XCB REQUIRED xcb xcb-ewmh xcb-icccm xcb-keysyms)

add_executable(r4-wm)

target_sources(r4-wm
        PRIVATE
        src/r4.cpp
)

target_include_directories(r4-wm PRIVATE ${XCB_INCLUDE_DIRS})
target_link_libraries(r4-wm PRIVATE ${XCB_LIBRARIES})