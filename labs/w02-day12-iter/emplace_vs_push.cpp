// emplace_back vs push_back：拷贝/移动次数实测
// 环境：MinGW g++ 8.1.0 -std=c++17 -O2（计数在构造函数里做副作用，不受优化影响）
#include <cstdio>
#include <utility>
#include <vector>

static int g_copy = 0;
static int g_move = 0;
static void reset() { g_copy = g_move = 0; }

struct Track {
    int id;
    explicit Track(int v = 0) : id(v) {}
    Track(const Track& o) : id(o.id) { ++g_copy; }
    Track(Track&& o) noexcept : id(o.id) { ++g_move; }
};

// 移动构造没标 noexcept
struct Slow {
    int id;
    explicit Slow(int v = 0) : id(v) {}
    Slow(const Slow& o) : id(o.id) { ++g_copy; }
    Slow(Slow&& o) : id(o.id) { ++g_move; }
};

static void report(const char* name, int baseCopy, int baseMove) {
    std::printf("%-46s copy=%-2d move=%d\n", name, g_copy - baseCopy, g_move - baseMove);
}

int main() {
    std::vector<Track> v;
    v.reserve(16);   // 先排除扩容干扰，只看「放进去这一次」的代价

    reset();
    v.emplace_back(7);
    report("A. emplace_back(7)          （预留容量）", 0, 0);

    reset();
    v.push_back(Track(7));
    report("B. push_back(Track(7))      （预留容量）", 0, 0);

    Track t(7);
    reset();
    v.push_back(t);
    report("C. push_back(t)  左值       （预留容量）", 0, 0);

    reset();
    v.push_back(std::move(t));
    report("D. push_back(std::move(t))  （预留容量）", 0, 0);

    reset();
    v.emplace_back(Track(7));
    report("E. emplace_back(Track(7))   （预留容量）", 0, 0);

    std::vector<Track> v2;   // 不 reserve：看扩容搬移
    reset();
    v2.emplace_back(1);
    v2.emplace_back(2);
    v2.emplace_back(3);
    report("F. vector<Track> 不 reserve，emplace_back x3", 0, 0);

    std::vector<Track> v3;
    reset();
    v3.push_back(Track(1));
    v3.push_back(Track(2));
    v3.push_back(Track(3));
    report("G. vector<Track> 不 reserve，push_back(Track) x3", 0, 0);

    std::vector<Slow> v4;    // 移动构造没有 noexcept
    reset();
    v4.push_back(Slow(1));
    v4.push_back(Slow(2));
    v4.push_back(Slow(3));
    report("H. vector<Slow> 不 reserve，移动无 noexcept x3", 0, 0);
    return 0;
}
