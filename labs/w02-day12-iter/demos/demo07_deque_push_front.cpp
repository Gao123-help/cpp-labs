// demo07：deque push_front/push_back -> 所有迭代器失效（分段数组，与 list 不同）
#include <cstdio>
#include <deque>

int main() {
    std::deque<int> d{1, 2, 3};
    auto it = d.begin();
    d.push_front(0);   // 触发分段数组重新分配，所有迭代器失效
    std::printf("*it=%d\n", *it);   // UB
    return 0;
}