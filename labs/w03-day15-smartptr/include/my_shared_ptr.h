#pragma once

#include <atomic>
#include <cstddef>
#include <utility>

template <typename T>
class SharedPtr {
private:
    struct ControlBlock {
        T* ptr;
        std::atomic<long> strong;
        explicit ControlBlock(T* p, long n = 1) : ptr(p), strong(n) {}
    };

    T* ptr_ = nullptr;
    ControlBlock* ctrl_ = nullptr;

    // 私有：放弃「我这一份」引用；若我是最后一个持有者，析构对象并释放控制块
    void release() noexcept {
        if (ctrl_ && --ctrl_->strong == 0) {
            delete ctrl_->ptr;
            delete ctrl_;
        }
        ptr_ = nullptr;
        ctrl_ = nullptr;
        // TODO(S1)：见 2.3 第 1 条。提示：
        //   1) 先判 ctrl_ 是否为空（空对象/已 move 走的对象析构时什么都不做）
        //   2) 原子减一（用 --ctrl_->strong，它是 seq_cst 的 RMW）
        //   3) 减到 0 → delete ctrl_->ptr; delete ctrl_;
        //   4) 最后把 ptr_ 和 ctrl_ 都置 nullptr（幂等：release 调两次也安全）
    }

public:
    SharedPtr() noexcept = default;

    // 从裸指针接管：nullptr 不建控制块；否则新建 ControlBlock（strong=1）
    explicit SharedPtr(T* p) : ptr_(p), ctrl_(p ? new ControlBlock(p) : nullptr) {}

    // 拷贝构造：共享控制块，强计数 +1（ctrl_ 为空时不能解引用！）
    SharedPtr(const SharedPtr& o) noexcept : ptr_(o.ptr_), ctrl_(o.ctrl_) {
        // TODO(S2)
        if (ctrl_) {
            ++ctrl_->strong;
        }
    }

    // 移动构造：计数不变，直接偷指针，然后把源置空
    SharedPtr(SharedPtr&& o) noexcept : ptr_(o.ptr_), ctrl_(o.ctrl_) {
        // TODO(S3)
        o.ptr_ = nullptr;
        o.ctrl_ = nullptr;
    }

    // 拷贝赋值：copy-and-swap（防自赋值先 release 把自己删了）
    SharedPtr& operator=(const SharedPtr& o) noexcept {
        // TODO(S4)
        if (this != &o) {
            SharedPtr tmp(o);                  // 先拿一份新计数再放旧（防自家赋自家中间归零）
            swap(tmp);
        }
        return *this;
    }

    // 移动赋值：先判自赋值 → 释放自己旧对象 → 接管源的 → 源置空
    SharedPtr& operator=(SharedPtr&& o) noexcept {
        // TODO(S5)
        if(this != &o){
            release();
            ptr_ = o.ptr_;
            ctrl_ = o.ctrl_;
            o.ptr_ = nullptr;
            o.ctrl_ = nullptr;
        }
        return *this;
    }

    ~SharedPtr() { release(); }

    T* get() const noexcept { return ptr_; }
    T& operator*() const noexcept { return *ptr_; }          // 空指针解引用是 UB，与标准库一致
    T* operator->() const noexcept { return ptr_; }
    explicit operator bool() const noexcept { return ptr_ != nullptr; }

    long use_count() const noexcept {
        return ctrl_ ? ctrl_->strong.load() : 0L;
    }

    // reset：释放旧对象，接管 p（默认 nullptr = 清空）
    void reset(T* p = nullptr) {
        if (p == ptr_) return;  // 自赋值
        release();
        ptr_ = p;
        ctrl_ = p ? new ControlBlock(p) : nullptr;
        // TODO(S6)：注意先判 p == ptr_ 自赋值，否则 reset(get()) 会先删掉再接管悬垂地址
    }

    void swap(SharedPtr& o) noexcept {
        // TODO(S7)
        std::swap(ptr_, o.ptr_);
        std::swap(ctrl_, o.ctrl_);
    }
};
