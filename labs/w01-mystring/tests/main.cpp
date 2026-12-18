#include "MyString.h"
#include <iostream>
#include <cstring>
#include <cassert>
#include <vector>

#include "FileHandle.h"
#include <cassert>
#include <cstdio>
#include <fcntl.h>
#include <unistd.h>
#include <utility>

int main() {
    // MyString a;              // DEFAULT
    // MyString b("hello");     // FROM_CSTR
    // MyString c(b);           // COPY

    // std::cout << "b = " << b.c_str() << ", size=" << b.size() << "\n";
    // std::cout << "c = " << c.c_str() << ", size=" << c.size() << "\n";

    // // 验收：内容相同，但内存是两块不同的（证明深拷贝）
    // assert(b.size() == 5);
    // assert(std::strcmp(b.c_str(), "hello") == 0);
    // assert(std::strcmp(c.c_str(), b.c_str()) == 0);
    // assert(c.c_str() != b.c_str());

    // a = b;
    // std::cout <<"---"<<"\n";
    // b = b;
    // std::cout << "b = " << b.c_str() << "\n";   // ← 这一句才触发
    // std::cout << "b.size() = " << b.size() << "\n";

    // MyString a("hello");
    // MyString b(a);                 // 期望 COPY_CTOR
    // MyString c(std::move(a));      // 期望 MOVE_CTOR；之后 a 不能再用内容

    // MyString d("world");
    // d = std::move(b);              // 期望 MOVE_ASSIGN

    // MyString e("x"); e = std::move(e);   // 自移动赋值，不能崩

    // const MyString f("world");
    // MyString g(std::move(f));      // 期望 COPY_CTOR！不是 MOVE
    // std::vector<MyString> v;
    // for (int i = 0; i < 8; ++i) 
    //   v.emplace_back("123456789012345");   //   看扩容时打印的是 MOVE 还是 COPY

  MyString a("Hello, ");
  MyString b("World!");
  MyString c = a + b;
  std::cout << c << "\n";          // 期望：Hello, World!
  std::cout << a << " + " << b << "\n";
  return 0;
}
