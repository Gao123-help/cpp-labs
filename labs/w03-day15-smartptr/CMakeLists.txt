cmake_minimum_required(VERSION 3.10)
project(w03_day15_smartptr LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 验收要求：-Wall -Wextra 零 warning；ASan 查 UAF/double free/泄漏；UBSan 查未定义行为
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -Wpedantic -g -O1 -fsanitize=address,undefined")

add_executable(test_shared_ptr tests/test_shared_ptr.cpp)
target_include_directories(test_shared_ptr PRIVATE include)

add_executable(test_file_handle tests/test_file_handle.cpp src/file_handle.cpp)
target_include_directories(test_file_handle PRIVATE include)