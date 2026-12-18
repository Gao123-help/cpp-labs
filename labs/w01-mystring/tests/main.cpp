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

static void test_filehandle() {
  const char* path = "/tmp/fh_demo.txt";
  const char kMsg[] = "hello raii";
  constexpr std::size_t kLen = sizeof(kMsg) - 1;
  // 准备测试文件
  {
    int wfd = ::open(path, O_WRONLY | O_CREAT | O_TRUNC, 0600);
    assert(wfd >= 0);
    assert(::write(wfd, kMsg, kLen) == static_cast<ssize_t>(kLen));
    ::close(wfd);
  }
  FileHandle fh(path);
  assert(fh.valid());

  //移动构造
  char buf[64] = {};
  ssize_t n = fh.read(buf, sizeof(buf) - 1);
  assert(n == static_cast<ssize_t>(kLen));
  assert(std::strcmp(buf, kMsg) == 0);

  FileHandle fh2(std::move(fh));
  assert(fh.fd() == -1);
  assert(fh2.valid());

  // 移动赋值
  FileHandle fh3(path);
  int old_fd = fh3.fd();
  fh3 = std::move(fh2);
  assert(fh2.fd() == -1);
  assert(fh3.valid());
  assert(fh3.fd() != old_fd);

  // 不允许拷贝
  //FileHandle fh4(fh3);  // 编译错误：禁用拷贝构造
  // 幂等
  fh3.close();
  assert(fh3.fd() == -1);
  fh3.close();  // 再次关闭，不会崩溃
  

}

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

  // MyString a("Hello, ");
  // MyString b("World!");
  // MyString c = a + b;
  // std::cout << c << "\n";          // 期望：Hello, World!
  // std::cout << a << " + " << b << "\n";
  // return 0;
  test_filehandle();
}
