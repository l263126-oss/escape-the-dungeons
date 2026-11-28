
cmake_minimum_required(VERSION 3.16)

project(MazeEscape LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(MazeEscape main.cpp)

target_link_libraries(MazeEscape
    PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)
