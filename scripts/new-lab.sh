#!/usr/bin/env bash
# 用法：bash scripts/new-lab.sh w02-vector
set -euo pipefail
name="${1:?用法: bash scripts/new-lab.sh w02-vector}"
root="$(cd "$(dirname "$0")/.." && pwd)"
lab="$root/labs/$name"
lib="$(echo "$name" | tr '-' '_')"
mkdir -p "$lab/include" "$lab/src" "$lab/tests"
cat > "$lab/CMakeLists.txt" <<CMAKE
file(GLOB LIB_SRCS \${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp)
file(GLOB TEST_SRCS \${CMAKE_CURRENT_SOURCE_DIR}/tests/*.cpp)

if(NOT LIB_SRCS)
  message(STATUS "${name}: src/*.cpp 为空，跳过构建")
  return()
endif()

add_library(${lib} STATIC \${LIB_SRCS})
target_include_directories(${lib} PUBLIC include)

if(TEST_SRCS)
  add_executable(test_${lib} \${TEST_SRCS})
  target_link_libraries(test_${lib} PRIVATE ${lib})
  add_test(NAME test_${lib} COMMAND test_${lib})
endif()
CMAKE
cat > "$lab/README.md" <<README
# ${name}
README
echo "已创建 labs/${name}"
echo "下一步：往 include/ src/ tests/ 里放代码，然后 bash scripts/run-all.sh"
