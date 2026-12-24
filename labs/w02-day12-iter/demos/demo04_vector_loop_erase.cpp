// demo04：循环中 erase 不接返回值 -> 漏删 / 对已失效迭代器自增
// 正确写法：it = v.erase(it);   （erase 返回被删元素的下一个有效迭代器）
#include <cstdio>
#include <vector>

int main() {
    std::vector<int> v{1, 2, 2, 4};
    for (auto it = v.begin(); it != v.end(); ++it)
        if (*it % 2 == 0) v.erase(it);   // 错：erase 后 it 失效，仍被 ++it 使用
    for (int x : v) std::printf("%d ", x);   // 正确答案只有 1；错误写法会漏删
    std::printf("\n");
    return 0;
}