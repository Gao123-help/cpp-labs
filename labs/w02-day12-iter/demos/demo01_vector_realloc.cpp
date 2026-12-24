// 触发扩容
#include <cstdio>
#include <vector>

int main() {
    std::vector<int> v{1, 2, 3};   // capacity == 3
    auto it = v.begin();
    v.push_back(4);                 // 3 -> 6，重新分配 + 搬移，旧缓冲区释放
    std::printf("capacity=%zu size=%zu\n", v.capacity(), v.size());
    std::printf("*it=%d\n", *it);   // 旧迭代器：UB
    return 0;
}
