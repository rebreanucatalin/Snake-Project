cmake_minimum_required(VERSION 3.26)
project(Snake LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


include(FetchContent)

FetchContent_Declare(
    terminal_ctrl
    GIT_REPOSITORY https://github.com/dsmtE/terminal_ctrl
    GIT_TAG a911d289c86f812f02de5e16b4d39992b1d117cd
)

FetchContent_MakeAvailable(terminal_ctrl)

add_executable(snake
    src/main.cpp
    src/Board.cpp
    src/Snake.cpp
    src/Display.cpp
    src/Modifier.cpp
)


target_compile_features(snake PRIVATE cxx_std_20)

target_link_libraries(snake PRIVATE terminal_ctrl)
