#include "FileHandle.h"

#include <cerrno>
#include <fcntl.h>
#include <stdexcept>
#include <system_error>
#include <unistd.h>

FileHandle::FileHandle(const char* path) : fd_(-1) {
    fd_ = ::open(path, O_RDONLY);
    if (fd_ < 0) {
        throw std::system_error(errno, std::generic_category(), "Failed to open file");
    }
}

FileHandle::~FileHandle() {
    reset();
}

FileHandle::FileHandle(FileHandle&& other) noexcept : fd_(other.fd_) {
    other.fd_ = -1;
}

FileHandle& FileHandle::operator=(FileHandle&& other) noexcept {
    if (this != &other) {
        reset();
        fd_ = other.fd_;
        other.fd_ = -1;
    }
    return *this;
}

ssize_t FileHandle::read(void* buf, std::size_t n) {
    if (fd_ < 0) {
        errno = EBADF;
        return -1;
    }
    ssize_t r = 0;
    do {
        r = ::read(fd_, buf, n);
    } while (r < 0 && errno == EINTR);
    return r;
}

void FileHandle::close() noexcept { reset(); }

void FileHandle::reset() noexcept {
    if (fd_ >= 0) {
        ::close(fd_);
        fd_ = -1;
    }
}