cmake_minimum_required(VERSION 3.16)

project(app VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_VERBOSE_MAKEFILE ON)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_FLAGS "-Ofast -march=native -flto=auto -Wall -Wextra -Warith-conversion -Wpedantic -g -pg -ggdb")

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt6 REQUIRED COMPONENTS Network)
find_package(Qt6 REQUIRED COMPONENTS WebSockets)

qt_standard_project_setup()

add_subdirectory(src)
add_subdirectory(inc)

target_link_libraries(app PRIVATE Qt6::Widgets)
target_link_libraries(app PRIVATE Qt6::Network)
target_link_libraries(app PRIVATE Qt6::WebSockets)

set_target_properties(		app
				PROPERTIES
				WIN32_EXECUTABLE ON
    				MACOSX_BUNDLE ON
)
