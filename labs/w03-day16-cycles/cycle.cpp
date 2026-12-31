#include <cstring>
#include <iostream>
#include <memory>
#include <string>

// ---------- 坏版本：两条边都是 shared_ptr → 强引用成环 ----------
struct NodeBad {
    std::string name;
    std::shared_ptr<NodeBad> next;
    std::shared_ptr<NodeBad> prev;
    explicit NodeBad(std::string n) : name(std::move(n)) {}
    ~NodeBad() { std::cout << "~NodeBad " << name << "\n"; }
};

void leak_demo() {
    std::cout << "== leak_demo ==\n";
    auto a = std::make_shared<NodeBad>("a");
    auto b = std::make_shared<NodeBad>("b");
    std::cout << "赋值前: a=" << a.use_count() << " b=" << b.use_count() << "\n";

    // TODO C1：把两条边连起来：a->next 指向 b，b->prev 指向 a
    a->next = b;
    b->prev = a;

    // TODO C2：打印赋值后的两个强计数（先在心里/README 写下预期再跑）
    std::cout << "赋值后: a=" << a.use_count() << " b=" << b.use_count() << "\n";

    std::cout << "leak_demo 返回，a、b 即将析构\n";
    // TODO C3：这里为什么没有看到两次 ~NodeBad？跑完在 README 写一句
}

// ---------- 好版本：prev 改 weak_ptr → 环断成链 ----------
struct NodeGood {
    std::string name;
    std::shared_ptr<NodeGood> next;
    // TODO C4：把下面这行的类型改成 std::weak_ptr<NodeGood>
    std::weak_ptr<NodeGood> prev;
    explicit NodeGood(std::string n) : name(std::move(n)) {}
    ~NodeGood() { std::cout << "~NodeGood " << name << "\n"; }
};

void fixed_demo() {
    std::cout << "== fixed_demo ==\n";
    auto a = std::make_shared<NodeGood>("a");
    auto b = std::make_shared<NodeGood>("b");
    a->next = b;
    b->prev = a;
    std::cout << "赋值后: a=" << a.use_count() << " b=" << b.use_count() << "\n";   // TODO：填上你的预期再跑，看和 C2 差在哪

    // TODO C5：weak_ptr 不能直接 -> 或 *，先用 lock() 提升成 shared_ptr 再访问；
    //          判一下空，打印它指向的 name 以及此时的 use_count()
    //          写法：if (auto pa = b->prev.lock()) { std::cout << ... << pa->name << ...; }
    if (auto pa = b->prev.lock()) {
        std::cout << "b->prev 指向的 name=" << pa->name << " use_count=" << pa.use_count() << "\n";
    } else {
        std::cout << "b->prev 已经过期\n";
    }

    std::cout << "fixed_demo 返回\n";
}

int main(int argc, char** argv) {
    if (argc > 1 && std::strcmp(argv[1], "leak") == 0) leak_demo();
    fixed_demo();
    std::cout << "main 结束\n";
    return 0;
}