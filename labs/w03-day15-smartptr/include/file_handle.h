#pragma once

#include <cstdio>          // std::FILE / std::fopen / std::fclose
#include "my_unique_ptr.h"

// deleter：把 FILE* 的释放动作定义为 fclose
struct FileCloser {
    void operator()(std::FILE* f) const noexcept {
        // TODO(F1)：判空后 fclose（fclose(nullptr) 是 UB）
        if (f) {
            std::fclose(f);
        }
    }
};

// 别名：FILE* 配 FileCloser，而不是默认的 delete
using FileHandle = UniquePtr<std::FILE, FileCloser>;

// 工厂声明（定义在 src/file_handle.cpp）
FileHandle open_file(const char* path, const char* mode);
