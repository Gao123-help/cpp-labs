#ifndef MYSTRING_H
#define MYSTRING_H

#include <cstddef>

class MyString {
public:
    MyString();                                // 默认构造
    MyString(const char* s);                   // 从 C 串构造
    MyString(const MyString& other);           // 拷贝构造
    MyString& operator=(const MyString& o);    // 拷贝赋值（Day 4 实现）
    MyString(MyString&& o) noexcept;              // 移动构造
    MyString& operator=(MyString&& o) noexcept;   // 移动赋值
    ~MyString();                               // 析构

    const char* c_str() const { return buf_; }
    std::size_t size()  const { return len_; }

private:
    char* buf_;        // 指向堆上的字符数组，长度 len_ + 1（结尾 '\0'）
    std::size_t len_;  // 字符个数，不含 '\0'
};

#endif // MYSTRING_H

