#include "MyString.h"
#include <iostream>
#include <cstring>
#include <cassert>

int main() {
    MyString a;              // DEFAULT
    MyString b("hello");     // FROM_CSTR
    MyString c(b);           // COPY

    std::cout << "b = " << b.c_str() << ", size=" << b.size() << "\n";
    std::cout << "c = " << c.c_str() << ", size=" << c.size() << "\n";

    // 验收：内容相同，但内存是两块不同的（证明深拷贝）
    assert(b.size() == 5);
    assert(std::strcmp(b.c_str(), "hello") == 0);
    assert(std::strcmp(c.c_str(), b.c_str()) == 0);
    assert(c.c_str() != b.c_str());

    a = b;
    std::cout <<"---"<<"\n";
    b = b;
    std::cout << "b = " << b.c_str() << "\n";   // ← 这一句才触发
    std::cout << "b.size() = " << b.size() << "\n";

    return 0;
}
