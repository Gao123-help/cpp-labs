#!/usr/bin/env bash
# 一键：编译（Debug + ASan/UBSan）+ 跑全部测试
# 用法：bash scripts/run-all.sh            普通跑
#       bash scripts/run-all.sh --valgrind  额外对每个测试跑 valgrind（慢，收尾用）
set -euo pipefail
root="$(cd "$(dirname "$0")/.." && pwd)"
build="$root/build"
cmake -S "$root" -B "$build" -DCMAKE_BUILD_TYPE=Debug -DENABLE_ASAN=ON
cmake --build "$build" -j"$(nproc)"
ctest --test-dir "$build" --output-on-failure

if [ "${1:-}" = "--valgrind" ]; then
  command -v valgrind >/dev/null || { echo "未安装 valgrind: sudo apt install -y valgrind"; exit 1; }
  mapfile -t bins < <(find "$build" -maxdepth 3 -type f -executable -name 'test_*')
  for b in "${bins[@]}"; do
    echo "== valgrind $b =="
    valgrind --leak-check=full --error-exitcode=1 "$b" 2>&1 | tail -5
  done
fi
