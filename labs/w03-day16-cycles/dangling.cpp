#include <cstring>
#include <functional>
#include <iostream>
#include <memory>

// ---------- 坏版本：返回捕获局部变量引用的 lambda ----------
std::function<int()> bad() {
    int x = 5;
    // TODO D1：把捕获列表改成按引用捕获（[&] 或 [&x]）——
    //          现在 [ ] 没捕获 x，编译会报错，改完才能编过

    return [&x]() { return x; };
}

// ---------- 好版本 1：按值捕获 ----------
std::function<int()> good_value() {
    int x = 5;
    return [x]() { return x; };
    // TODO D2：写一句：这个闭包类里的 x 是什么类型成员？为什么 bad() 返回后它没悬垂？
    //          答：闭包类里的 x 是 int 类型成员，按值捕获会把 x 的值拷贝到闭包对象里，所以 bad() 返回后它不会悬垂。
}

// ---------- 好版本 2：把所有权搬进闭包（C++14 init-capture）----------
auto good_shared() {
    auto up = std::make_unique<int>(5);
    // TODO D3：这里用 [p = std::move(up)] 把 unique_ptr 移进闭包；
    //          想一想为什么不能写成 [up]（编译报什么？）
    return [p = std::move(up)]() { return *p; };
}

int main(int argc, char** argv) {
    if (argc > 1 && std::strcmp(argv[1], "bad") == 0) {
        auto f = bad();
        std::cout << "bad(): " << f() << "\n";   // ← 悬垂读，ASan 在这里报
    }
    std::cout << "good_value(): " << good_value()() << "\n";
    std::cout << "good_shared(): " << good_shared()() << "\n";
    return 0;
}