#include "file_handle.h"

FileHandle open_file(const char* path, const char* mode) {
    // TODO(F2)：fopen 返回 FILE*（可能失败为 nullptr），直接交给 FileHandle 构造即可
    return FileHandle(std::fopen(path, mode));
}