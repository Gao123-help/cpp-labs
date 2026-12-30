#pragma once

#include <cstddef>
#include <memory>      // std::default_delete
#include <utility>

template <typename T, typename D = std::default_delete<T>>
class UniquePtr : private D {
public:
    using pointer = T*;
    using deleter_type = D;

    UniquePtr() noexcept : D(), p_(nullptr) {}
    explicit UniquePtr(T* p) noexcept : D(), p_(p) {}
    UniquePtr(T* p, D d) noexcept : D(std::move(d)), p_(p) {}   // B5 有状态 deleter 用

    // 禁拷贝：独占语义 + 无控制块，拷贝必 double free
    UniquePtr(const UniquePtr&) = delete;
    UniquePtr& operator=(const UniquePtr&) = delete;

    // 移动构造：偷指针、源置空、转移 deleter
    UniquePtr(UniquePtr&& o) noexcept : D(std::move(o.deleter())), p_(o.p_) {
        // TODO(U1)
        o.p_ = nullptr;
    }

    // 移动赋值：判自赋值 → 释放自己的旧资源 → 接管 → 源置空
    UniquePtr& operator=(UniquePtr&& o) noexcept {
        // TODO(U2)
        if (this != &o) {
            deleter()(p_);
            p_ = o.p_;
            deleter() = std::move(o.deleter());
            o.p_ = nullptr;
        }
        return *this;
    }

    // 析构：必须调 deleter，不能 delete p_（FILE* 走 fclose 而不是 delete）
    ~UniquePtr() {
        // TODO(U3)
        deleter()(p_);
    }

    T* get() const noexcept { return p_; }
    T& operator*() const noexcept { return *p_; }
    T* operator->() const noexcept { return p_; }
    explicit operator bool() const noexcept { return p_ != nullptr; }

    T* release() noexcept {                          // 放弃所有权，返回裸指针，不释放
        T* t = p_;
        p_ = nullptr;
        return t;
    }

    void reset(T* q = nullptr) noexcept {
        // TODO(U4)：先判 q == p_（防 reset(get())），再释放旧资源，最后接管 q
        if (q != p_) {
            deleter()(p_);
            p_ = q;
        }
    }

    void swap(UniquePtr& o) noexcept {
        // TODO(U5)：交换 p_ 和 deleter
        std::swap(p_, o.p_);
        std::swap(deleter(), o.deleter());
    }

    // EBO 访问器：私有继承的 D 要用它来取自己的 deleter 引用
    D& deleter() noexcept { return *this; }
    const D& deleter() const noexcept { return *this; }

private:
    T* p_ = nullptr;
};