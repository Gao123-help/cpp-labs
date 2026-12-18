#ifndef FILE_HANDLE_H
#define FILE_HANDLE_H

#include <cstddef>
#include <sys/types.h>
class FileHandle {
public:
    explicit FileHandle(const char* path);
    ~FileHandle();
    FileHandle(const FileHandle&) = delete;
    FileHandle& operator=(const FileHandle&) = delete;
    FileHandle(FileHandle&& other) noexcept;
    FileHandle& operator=(FileHandle&& other) noexcept;
    int fd() const { return fd_; }    
    bool valid() const noexcept { return fd_ >= 0; }

    ssize_t read(void* buf, std::size_t n);
    void close() noexcept;
private:
    void reset() noexcept;
    int fd_;   // -1 表示不持有资源
};


#endif // FILE_HANDLE_H
