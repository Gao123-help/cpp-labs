// demo02：vector insert 中间位置 -> 插入点及之后迭代器失效（不扩容也失效）
#include <cstdio>
#include <vector>

int main() {
    std::vector<int> v{1, 2, 3, 4, 5};
    auto it = v.begin() + 2; // 指向元素 3
    v.insert(it, 99);        // 在中间插入元素，触发迭代器失效
    std::printf("capacity=%zu size=%zu\n", v.capacity(), v.size());
    std::printf("*it=%d\n", *it); // UB：旧迭代器失效
    return 0;
}