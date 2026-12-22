#include "temple.h"
#include <iostream>

// 显式实例化：可以写在头文件里（不推荐，多个 .cpp 会重复实例化），
// 通常写在某个 .cpp 的文件作用域；这里演示语法
template int myMax<int>(const int&, const int&);

int main() {
    std::cout << myMax(3, 5) << "\n";            // 推导 T=int
    // myMax(3, 5.0);                            // ? 推导冲突：int vs double
    std::cout << myMax<double>(3, 5.0) << "\n";  // 显式指定 T=double 可以（5 转 double）

    Box<int> bi(42);
    Box<const char*> bs("hello");   // 全特化
    int x = 7;
    Box<int*> bp(&x);               // 偏特化 Box<T*>
    std::cout << bi.get() << " / " << bs.get() << " / " << *bp.get() << "\n";
    return 0;
}
