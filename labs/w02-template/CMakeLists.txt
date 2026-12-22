file(GLOB LIB_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
file(GLOB TEST_SRCS ${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp)

if(NOT LIB_SRCS)
  message(STATUS "w02-template: src/*.cpp 为空，跳过构建")
  return()
endif()

add_library(w02_template STATIC ${LIB_SRCS})
target_include_directories(w02_template PUBLIC include)

if(TEST_SRCS)
  add_executable(test_w02_template ${TEST_SRCS})
  target_link_libraries(test_w02_template PRIVATE w02_template)
  add_test(NAME test_w02_template COMMAND test_w02_template)
endif()
