// demo05：map erase 当前迭代器 -> 只有被删的迭代器失效，其他迭代器仍有效
#include <cstdio>
#include <map>

int main(){
    std::map<int, int> m{{1,10},{2,20},{3,30}};
    auto it = m.find(2);            // 指向 key=2 的元素
    auto it2 = std::next(it);
    m.erase(it);
    std::printf("it2=%d\n", it2->second);   // 02 仍有效
    std::printf("erased=%d\n", it->second);   // 失效
    return 0;
}