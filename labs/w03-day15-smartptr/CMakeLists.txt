cmake_minimum_required(VERSION 3.16)
project(w03_day15_smartptr LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_ASAN "Enable AddressSanitizer + UndefinedBehaviorSanitizer" ON)

add_executable(test_shared_ptr tests/test_shared_ptr.cpp)
target_include_directories(test_shared_ptr PRIVATE include)
target_compile_options(test_shared_ptr PRIVATE -Wall -Wextra -Wpedantic -g -O1)

add_executable(test_file_handle tests/test_file_handle.cpp src/file_handle.cpp)
target_include_directories(test_file_handle PRIVATE include)
target_compile_options(test_file_handle PRIVATE -Wall -Wextra -Wpedantic -g -O1)

if(ENABLE_ASAN)
    foreach(tgt test_shared_ptr test_file_handle)
        target_compile_options(${tgt} PRIVATE -fsanitize=address,undefined -fno-omit-frame-pointer)
        target_link_options(${tgt} PRIVATE -fsanitize=address,undefined)
    endforeach()
endif()

enable_testing()
add_test(NAME shared_ptr COMMAND test_shared_ptr)
add_test(NAME file_handle COMMAND test_file_handle)
