file(GLOB LIB_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
file(GLOB TEST_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp)

if(NOT LIB_SRCS)
  message(STATUS "w01-mystring: src/*.cpp 为空，跳过构建")
  return()
endif()

add_library(w01_mystring STATIC ${LIB_SRCS})
target_include_directories(w01_mystring PUBLIC include)

if(TEST_SRCS)
  add_executable(test_w01_mystring ${TEST_SRCS})
  target_link_libraries(test_w01_mystring PRIVATE w01_mystring)
  add_test(NAME test_w01_mystring COMMAND test_w01_mystring)
endif()
