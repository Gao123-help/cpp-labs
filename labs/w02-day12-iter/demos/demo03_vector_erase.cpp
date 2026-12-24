// demo03：vector erase 中间元素 -> 被删位置及之后的迭代器失效
#include <cstdio>
#include <vector>

int main() {
    std::vector<int> v{10, 20, 30, 40};
    auto it = v.begin() + 1;        // 指向 20
    v.erase(it);
    std::printf("*it=%d\n", *it);   // UB
    return 0;
}