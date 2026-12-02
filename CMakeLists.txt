cmake_minimum_required(VERSION 3.20)
project(Splay_Text_Editor LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)  # для подсказок clangd в VS Code
add_compile_options(-Wall -Wextra -Wpedantic -Werror)
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()
include_directories(include)

set(EDITOR_SOURCES src/splay_tree.cpp src/text_editor.cpp)

add_executable(text_editor src/main.cpp src/demo.cpp ${EDITOR_SOURCES})

enable_testing()
add_executable(manual_tests tests/manual_tests.cpp ${EDITOR_SOURCES})
add_test(NAME manual_tests COMMAND manual_tests)
