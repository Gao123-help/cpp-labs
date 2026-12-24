#!/usr/bin/env bash
# 编译并逐个运行 w02-day12-iter 的 8 个 demo + 对照组 + emplace 计数
# - Ubuntu：自动启用 ASan（g++ -fsanitize=address，可抓堆 use-after-free）
# - Windows MinGW：无 libasan 时退化为 -D_GLIBCXX_DEBUG -static（抓迭代器失效）
set -u
cd "$(dirname "$0")"
CXX=${CXX:-g++}
case "$(uname -s)" in MINGW*|MSYS*|CYGWIN*) EXE=".exe" ;; *) EXE="" ;; esac
BASE="-std=c++17 -g -Wall -Wextra -D_GLIBCXX_DEBUG"
mkdir -p out

printf 'int main(){return 0;}\n' > out/_asan_probe.cpp
if $CXX $BASE -fsanitize=address out/_asan_probe.cpp -o "out/_asan_probe$EXE" >/dev/null 2>&1; then
    MODE="ASan + _GLIBCXX_DEBUG"
    FLAGS="$BASE -fsanitize=address -fno-omit-frame-pointer"
else
    MODE="_GLIBCXX_DEBUG（本机缺 libasan，退化）"
    FLAGS="$BASE -static"
fi
echo "# mode: $MODE"
echo "# compiler: $($CXX --version | head -1)"
echo

for f in demos/demo*.cpp demos/control_reserve.cpp emplace_vs_push.cpp; do
    name=$(basename "$f" .cpp)
    bin="out/$name$EXE"
    if ! $CXX $FLAGS "$f" -o "$bin" 2>"out/$name.build.log"; then
        echo "[BUILD FAIL] $name"; head -5 "out/$name.build.log"; continue
    fi
    output=$("$bin" 2>&1); code=$?
    echo "==== $name (exit=$code) ===="
    echo "$output" | head -12
    echo
done
