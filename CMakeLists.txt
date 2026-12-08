cmake_minimum_required(VERSION 3.15)
project(doudizhu LANGUAGES CXX)
# 强制 MSVC 编译器按 UTF-8 编译源码
if(MSVC)
    add_compile_options(/utf-8)
endif()
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(game_core
    src/Card.cpp
    src/Pattern.cpp
    src/GameController.cpp
)
target_include_directories(game_core PUBLIC src)

add_executable(doudizhu_console src/main.cpp)
target_link_libraries(doudizhu_console PRIVATE game_core)

add_executable(test_pattern tests/test_pattern.cpp)
target_link_libraries(test_pattern PRIVATE game_core)