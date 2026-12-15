# cpp-labs

[![ci](https://github.com/Gao123-help/cpp-labs/actions/workflows/ci.yml/badge.svg)](https://github.com/Gao123-help/cpp-labs/actions/workflows/ci.yml)

12 周 C++ 服务端路线的手写练习集：RAII、STL 底层、并发、Linux 系统编程、网络与性能分析。
每个 lab 都带单元测试，默认开启 ASan + UBSan。

## 目录

| lab | 主题 | 关键点 | 状态 |
|---|---|---|---|
| `w01-mystring` | 拷贝控制 | 深拷贝、自赋值、移动语义、三/五法则 | 进行中 |
| `w01-filehandle` | RAII | 禁拷贝、可移动、fd 管理 | 待开始 |
| `w02-vector` | STL 底层 | 扩容 2 倍、迭代器、异常安全 | 待开始 |
| `w03-threadpool` | 并发 | 任务队列、条件变量、优雅退出 | 待开始 |
| `w03-blocking-queue` | 并发 | 有界队列、虚假唤醒、关闭语义 | 待开始 |
| `w06-gdb-demos` | 调试 | 悬垂指针、泄漏、死锁 | 待开始 |
| `w07-perf-lab` | 性能 | perf、火焰图、cache miss | 待开始 |
| `w08-epoll-echo` | 网络 | epoll ET/LT、非阻塞、粘包拆包 | 待开始 |
| `w12-handwrite` | 手写 | LRU、跳表、环形缓冲区、无锁队列 | 待开始 |

## 构建与测试

环境：Ubuntu 22.04+ / g++ 11+ / CMake 3.16+ / valgrind

```bash
bash scripts/run-all.sh              # 编译 + ASan/UBSan 测试
bash scripts/run-all.sh --valgrind   # 额外跑 valgrind（收尾用）
```

## 新增一个 lab

```bash
bash scripts/new-lab.sh w02-vector
```

约定：每个 lab 固定 `include/` + `src/` + `tests/` + `CMakeLists.txt`，测试可执行文件名统一 `test_<lab>`。

## 进度

- [ ] W1 拷贝控制
- [ ] W2 面向对象 / 模板 / STL
- [ ] W3 现代 C++ 与并发
