#include "file_handle.h"
#include "my_unique_ptr.h"

#include <cassert>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <utility>

// 有状态 deleter（带函数指针成员），用来对照 B5 的 sizeof
struct FnDeleter {
    void (*fn)(std::FILE*) = nullptr;
    void operator()(std::FILE* f) const noexcept {
        if (f && fn) fn(f);
    }
};

int main() {
    // ——— B1 打开成功 → 写 → 出作用域关闭 → 读回校验 ———
    {
        FileHandle fh = open_file("out.txt", "w");
        assert(static_cast<bool>(fh));
        assert(fh.get() != nullptr);
        std::fputs("hello\n", fh.get());
    }                                                      // 这里 fclose + flush
    {
        FileHandle fh = open_file("out.txt", "r");
        assert(fh);
        char buf[16] = {};
        std::size_t n = std::fread(buf, 1, sizeof(buf), fh.get());
        assert(n == 6 && std::string(buf, n) == "hello\n");
    }

    // ——— B2 打开失败：空句柄、析构不调 fclose(nullptr) ———
    {
        FileHandle bad = open_file("/no/such/dir/x.txt", "w");
        assert(!bad && bad.get() == nullptr);
    }

    // ——— B3 移动转交：源为空，只有目标关闭 ———
    {
        FileHandle fh = open_file("out3.txt", "w");
        assert(fh);
        std::fputs("move\n", fh.get());
        FileHandle f2 = std::move(fh);
        assert(!fh && fh.get() == nullptr && f2);
    }                                                      // 只有 f2 析构 fclose
    {
        FileHandle fh = open_file("out3.txt", "r");
        char buf[16] = {};
        assert(std::fread(buf, 1, sizeof(buf), fh.get()) == 5);
    }

    // ——— B4 throw 路径：栈展开也要 fclose ———
    {
        bool caught = false;
        try {
            FileHandle fh = open_file("out2.txt", "w");
            std::fputs("x", fh.get());
            throw std::runtime_error("boom");
        } catch (const std::runtime_error&) {
            caught = true;
        }
        assert(caught);
    }
    {
        FileHandle fh = open_file("out2.txt", "r");
        char c = 0;
        assert(std::fread(&c, 1, 1, fh.get()) == 1 && c == 'x');
    }

    // ——— B5 sizeof 观察：空 deleter 走 EBO = 8；有状态 deleter = 16 ———
    {
        std::printf("sizeof(FileHandle)                  = %zu\n", sizeof(FileHandle));
        std::printf("sizeof(UniquePtr<FILE, FnDeleter>) = %zu\n",
                    sizeof(UniquePtr<std::FILE, FnDeleter>));
        assert(sizeof(FileHandle) == sizeof(void*));        // 8（64 位）

        FnDeleter fd{[](std::FILE* f) { if (f) std::fclose(f); }};
        UniquePtr<std::FILE, FnDeleter> p(std::fopen("out4.txt", "w"), fd);
        assert(p);
        assert(sizeof(p) == 2 * sizeof(void*));             // 16：deleter 带成员，EBO 失效
    }

    // ——— 额外：移动赋值到已有句柄，旧资源不能泄漏 ———
    {
        FileHandle a = open_file("out4.txt", "w");
        std::fputs("A", a.get());
        FileHandle b = open_file("out5.txt", "w");
        std::fputs("B", b.get());
        a = std::move(b);                                   // a 的原句柄应先关闭
        assert(!b && a);
    }
    {
        FileHandle chk = open_file("out4.txt", "r");
        char c = 0;
        assert(std::fread(&c, 1, 1, chk.get()) == 1 && c == 'A');
    }

    std::printf("test_file_handle: ALL B1-B5 PASSED\n");
    return 0;
}