#include "my_shared_ptr.h"

#include <cassert>
#include <cstdio>
#include <stdexcept>
#include <utility>

struct Track {
    int id;
    static int live;
    static int ctor;
    static int dtor;

    explicit Track(int v) : id(v) {
        ++live;
        ++ctor;
        std::printf("  [Track %d] ctor   live=%d\n", id, live);
    }
    Track(const Track&) = delete;             // 禁止拷贝本体，只让 SharedPtr 共享
    Track& operator=(const Track&) = delete;
    ~Track() {
        --live;
        ++dtor;
        std::printf("  [Track %d] dtor   live=%d dtor=%d\n", id, live, dtor);
    }
};
int Track::live = 0;
int Track::ctor = 0;
int Track::dtor = 0;

static void resetTrack() {
    Track::live = 0;
    Track::ctor = 0;
    Track::dtor = 0;
}

int main() {
    // ——— A1–A4 构造 / 拷贝 / 逐层析构 / sizeof ———
    {
        resetTrack();
        SharedPtr<Track> a(new Track(1));
        std::printf("sizeof(SharedPtr<Track>) = %zu\n", sizeof(a));
        assert(sizeof(a) == 2 * sizeof(void*));          // A1: 16
        assert(a.use_count() == 1L && Track::live == 1 && Track::dtor == 0);
        {
            auto b = a;                                    // A2
            assert(a.use_count() == 2L && b.use_count() == 2L);
            assert(b.get() == a.get() && Track::live == 1 && Track::dtor == 0);
        }                                                  // A3
        assert(a.use_count() == 1L && Track::live == 1 && Track::dtor == 0);
    }                                                      // A4
    assert(Track::dtor == 1 && Track::live == 0);

    // ——— A5 自赋值 ———
    {
        resetTrack();
        SharedPtr<Track> a(new Track(5));
        SharedPtr<Track>& ref = a;
        a = ref;                                           // 用引用绕开 -Wself-assign
        assert(a.use_count() == 1L && Track::live == 1 && Track::dtor == 0);
    }
    assert(Track::dtor == 1 && Track::live == 0);

    // ——— A6 移动构造 ———
    {
        resetTrack();
        SharedPtr<Track> a(new Track(6));
        SharedPtr<Track> m(std::move(a));
        assert(!a && a.get() == nullptr && a.use_count() == 0L);
        assert(m.use_count() == 1L && Track::live == 1 && Track::dtor == 0);
        assert(m->id == 6 && (*m).id == 6);
    }
    assert(Track::dtor == 1 && Track::live == 0);

    // ——— A7 移动赋值（目标原本持有对象） ———
    {
        resetTrack();
        SharedPtr<Track> m(new Track(70));
        SharedPtr<Track> m2(new Track(71));
        m2 = std::move(m);
        assert(!m && m.use_count() == 0L);
        assert(m2.use_count() == 1L && m2->id == 70);
        assert(Track::dtor == 1 && Track::live == 1);      // 71 被删，70 存活
    }
    assert(Track::dtor == 2 && Track::live == 0);

    // ——— A8 reset（清空 / 自赋值 / 换新对象） ———
    {
        resetTrack();
        SharedPtr<Track> p(new Track(8));
        p.reset();
        assert(!p && p.use_count() == 0L && Track::dtor == 1 && Track::live == 0);

        SharedPtr<Track> q(new Track(80));
        Track* raw = q.get();
        q.reset(raw);                                      // reset(get()) 必须安全
        assert(q.use_count() == 1L && q.get() == raw && Track::live == 1 && Track::dtor == 1);

        q.reset(new Track(81));
        assert(q.use_count() == 1L && q->id == 81 && Track::dtor == 2 && Track::live == 1);
    }
    assert(Track::dtor == 3 && Track::live == 0);

    // ——— A9 空构造 ———
    {
        SharedPtr<Track> e(nullptr);
        SharedPtr<Track> e2;
        assert(!e && e.use_count() == 0L);
        assert(!e2 && e2.use_count() == 0L);
        SharedPtr<Track> e3(e);                            // 拷贝空对象不能解引用空 ctrl_
        assert(!e3 && e3.use_count() == 0L);
        e3 = e;                                            // 空 = 空
        assert(!e3 && Track::live == 0);
    }

    // ——— A10 异常栈展开 ———
    {
        resetTrack();
        try {
            SharedPtr<Track> x(new Track(9));
            assert(x.use_count() == 1L);
            throw std::runtime_error("boom");
        } catch (const std::runtime_error&) {
            // 吞掉
        }
        assert(Track::dtor == 1 && Track::live == 0);
    }

    std::printf("test_shared_ptr: ALL A1-A10 PASSED\n");
    return 0;
}
