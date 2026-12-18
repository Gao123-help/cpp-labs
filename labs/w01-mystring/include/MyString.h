#ifndef MYSTRING_H
#define MYSTRING_H

#include <cstddef>
#include <iostream>
class MyString {
public:
    MyString();                                // 默认构造
    MyString(const char* s);                   // 从 C 串构造
    MyString(const MyString& other);           // 拷贝构造
    MyString& operator=(const MyString& o);    // 拷贝赋值（Day 4 实现）
    MyString(MyString&& o) noexcept;              // 移动构造
    MyString& operator=(MyString&& o) noexcept;   // 移动赋值
    MyString operator+(const MyString& other) const;
    ~MyString();                               // 析构

    const char* c_str() const { return buf_; }
    std::size_t size()  const { return len_; }

private:
    char* buf_;        // 指向堆上的字符数组，长度 len_ + 1（结尾 '\0'）
    std::size_t len_;  // 字符个数，不含 '\0'
    MyString(char* owned_buf, size_t n) : buf_(owned_buf), len_(n) {}
};
std::ostream& operator<<(std::ostream& os, const MyString& s);


#endif // MYSTRING_H

