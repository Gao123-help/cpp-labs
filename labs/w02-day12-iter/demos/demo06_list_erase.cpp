// demo06：list erase -> 只有被删节点的迭代器失效，其余节点不受影响
#include <cstdio>
#include <list>

int main() {
    std::list<int> l{1,2,3};
    auto it = std::next(l.begin());   // 指向 2
    auto it2 = std::next(it);          // 指向 3
    l.erase(it);
    std::printf("it2=%d\n", *it2);     // 03 仍有效
    std::printf("erased=%d\n", *it);   // 失效
    return 0;
}
