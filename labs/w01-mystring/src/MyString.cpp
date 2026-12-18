#include "MyString.h"
#include <cstring>
#include <iostream>

MyString::MyString() : buf_(nullptr), len_(0) {
    buf_ = new char[1];
    buf_[0] = '\0';
    len_ = 0;
    std::cout << "DEFAULT\n";
}

MyString::MyString(const char* s) : buf_(nullptr), len_(0) {
    if (s == nullptr){
        buf_ = new char[1];
        buf_[0] = '\0';
        len_ = 0;
    } else {
        len_ = strlen(s);
        buf_ = new char[len_ + 1];
        std::memcpy(buf_, s, len_+1);
    }

    // TODO 1：算出 len_ = strlen(s)
    // TODO 2：buf_ = new char[len_ + 1]
    // TODO 3：把 s 的内容（含末尾 '\0'）memcpy 到 buf_

    std::cout << "FROM_CSTR\n";
}

MyString::MyString(const MyString& other) : buf_(nullptr), len_(0) {
    // TODO 4：深拷贝 —— len_ = other.len_
    // TODO 5：buf_ = new char[len_ + 1]
    // TODO 6：memcpy(buf_, other.buf_, len_ + 1)
    len_ = other.len_;
    buf_ = new char[len_ + 1];
    memcpy(buf_, other.buf_, len_ + 1);

    std::cout << "COPY\n";
}

MyString::~MyString() {
    // TODO 7：释放 buf_
    len_ = 0;
    delete[]buf_;
    std::cout << "DTOR\n";
}

MyString& MyString::operator=(const MyString& o) {
    // 拷贝赋值。1、判断自赋值
    // 2、释放自己已有的
    // 3、拷贝
    std::cout << "ASSIGN\n";
    if (this == &o){
        return *this;
    }
    delete[]buf_;
    len_ = o.len_;
    buf_ = new char[len_+1];
    std::memcpy(buf_,o.buf_,len_+1);

   return *this;
}

MyString::MyString(MyString&& o) noexcept : buf_(o.buf_), len_(o.len_) {
    o.buf_ = nullptr;
    o.len_ = 0;
    std::cout << "MOVE\n";
}

MyString& MyString::operator=(MyString&& o) noexcept {
    std::cout << "MOVE_ASSIGN\n";
    if (this == &o) {
        return *this;
    }
    delete[] buf_;
    buf_ = o.buf_;
    len_ = o.len_;
    o.buf_ = nullptr;  // 移动需要将源置空
    o.len_ = 0;
    return *this;
}

MyString MyString::operator+(const MyString& other) const{
    size_t n = len_ + other.len_;
    char* buf = new char[n+1];
    std::memcpy(buf,buf_,len_);
    std::memcpy(buf+len_,other.buf_,other.len_);
    buf[n] = '\0';
    return MyString(buf,n);

}

std::ostream& operator<<(std::ostream& os, const MyString& s){
    return os<<s.c_str();
}
