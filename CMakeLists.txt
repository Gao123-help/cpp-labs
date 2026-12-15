cmake_minimum_required(VERSION 3.16)
project(cpp_labs LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

option(ENABLE_ASAN "Enable AddressSanitizer + UBSan" ON)
if(ENABLE_ASAN)
  add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer -g)
  add_link_options(-fsanitize=address,undefined)
endif()
add_compile_options(-Wall -Wextra -Wpedantic)

enable_testing()

# 自动收 labs/* 下所有带 CMakeLists.txt 的子目录
file(GLOB LAB_DIRS RELATIVE ${CMAKE_CURRENT_SOURCE_DIR}/labs
     ${CMAKE_CURRENT_SOURCE_DIR}/labs/*)
foreach(d ${LAB_DIRS})
  if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/labs/${d}/CMakeLists.txt)
    add_subdirectory(labs/${d})
  endif()
endforeach()
