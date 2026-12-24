// 对照组：reserve 预留足够容量后 push_back 不触发扩容 -> 迭代器仍有效
#include <cstdio>
#include <vector>
int main() {
    std::vector<int> v;
    v.reserve(100); // 预留足够容量
    v.push_back(1);
    v.push_back(2);
    auto it = v.begin();
    printf("it: %d\n", *it); // 输出第一个元素
    return 0;

}
