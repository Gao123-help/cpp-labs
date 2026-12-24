// demo08：vector 元素引用/指针也会失效（_GLIBCXX_DEBUG 抓不到，只有 ASan 抓）
#include <cstdio>
#include <vector>

int main() {
    std::vector<int> v{1, 2, 3};
    int& ref = v[1];   // 引用指向元素 2
    int* ptr = &v[2];  // 指针指向元素 3
    v.push_back(4);    // 触发重新分配，所有引用和指针失效
    std::printf("ref=%d\n", ref);   // UB
    std::printf("ptr=%d\n", *ptr);   // UB
    return 0;
}