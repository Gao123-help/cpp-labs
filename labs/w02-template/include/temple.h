#pragma once
#include <utility>
// 函数模板
template <typename T>
T myMax(const T& a, const T& b) {return a>b?a:b;}
// 类模板
template <typename T>
class Box{
public:
    explicit Box(const T& v):value_(v){}
    const T& get(){return value_;}
private:

    T value_;
};


// 全特化
template <>
class Box<const char*>{
public:
    explicit Box(const char* v):value_(v){}
    const char* get() const {return value_;}

private:
    const char* value_;
};

// 偏特化
template<typename T>
class Box<T*>{
public:
    explicit Box(T*v):value_(v){}
    T*get() const {return value_;}
private:
    T* value_;
};

// 4. 模板化 swap
template <typename T>
void mySwap(T& a, T& b) noexcept {
    T tmp = std::move(a);
    a = std::move(b);
    b = std::move(tmp);
}