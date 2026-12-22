// bad_main.cpp —— 只写声明，编译期看不到定义
template <typename T> T twice(T x);    // 声明（没有定义）
int main() { return twice(21); }