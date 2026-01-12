#include "../exercise.h"
#include <cstring>
// READ: 类模板 <https://zh.cppreference.com/w/cpp/language/class_template>

template<class T>
struct Tensor4D {
    unsigned int shape[4];
    T *data;

    Tensor4D(unsigned int const shape_[4], T const *data_) {
        unsigned int size = 1;
        // TODO: 填入正确的 shape 并计算 size
        for(int i = 0; i < 4; i++){
            shape[i] = shape_[i];
            size *= shape_[i];
        }
        data = new T[size];
        std::memcpy(data, data_, size * sizeof(T));
    }
    ~Tensor4D() {
        delete[] data;
    }

    // 为了保持简单，禁止复制和移动
    Tensor4D(Tensor4D const &) = delete;
    Tensor4D(Tensor4D &&) noexcept = delete;
/*
[ 47%]: cache compiling.release 22_class_template/main.cpp
error: 22_class_template/main.cpp:37:31: error: member reference base type 'Tensor4D<T> *' is not a structure or union
   37 |             shape_size *= this.shape[i];
      |                           ~~~~^~~~~~
22_class_template/main.cpp:38:20: error: member reference base type 'Tensor4D<T> *' is not a structure or union
   38 |             if(this.shape[i] != others.shape[i] && others.shape[i] != 1) {
   问题根源：在成员函数中使用了 this.shape[i] 和 this.data[i]，但 this 是一个指针，应该使用 this->shape[i] 或直接使用 shape[i]。
*/
    // 这个加法需要支持“单向广播”。
    // 具体来说，`others` 可以具有与 `this` 不同的形状，形状不同的维度长度必须为 1。
    // `others` 长度为 1 但 `this` 长度不为 1 的维度将发生广播计算。
    // 例如，`this` 形状为 `[1, 2, 3, 4]`，`others` 形状为 `[1, 2, 1, 4]`，
    // 则 `this` 与 `others` 相加时，3 个形状为 `[1, 2, 1, 4]` 的子张量各自与 `others` 对应项相加。
    Tensor4D &operator+=(Tensor4D const &others) {
        // TODO: 实现单向广播的加法
        unsigned int shape_size = 1;
        for(int i = 0; i < 4; i++){
            shape_size *= shape[i];
            if(shape[i] != others.shape[i] && others.shape[i] != 1) {
                throw std::runtime_error("Shape mismatch");
            }
        }
        for(unsigned int i = 0; i < shape_size; i++){
            // i  = this.data[idx]
            // need correspond others.data[idx]
            // 计算当前索引在各个维度上的位置
            unsigned int idx[4];
            unsigned int stride = 1;
            for(int j = 3; j >= 0; j--){
                idx[j] = (i / stride) % shape[j];
                stride *= shape[j];
            }
            // 计算广播后的索引， 即对应的others的idx
            unsigned int otherIdx = 0;
            stride = 1;
            for(int j = 3; j >= 0; --j){
                otherIdx += (others.shape[j] == 1 ? 0 : idx[j]) * stride;
                stride *= others.shape[j];
            }
            data[i] += others.data[otherIdx];
        }
        return *this;
    }
};

// ---- 不要修改以下代码 ----
int main(int argc, char **argv) {
    {
        unsigned int shape[]{1, 2, 3, 4};
        // clang-format off
        int data[]{
             1,  2,  3,  4,
             5,  6,  7,  8,
             9, 10, 11, 12,

            13, 14, 15, 16,
            17, 18, 19, 20,
            21, 22, 23, 24};
        // clang-format on
        auto t0 = Tensor4D(shape, data);
        auto t1 = Tensor4D(shape, data);
        t0 += t1;
        for (auto i = 0u; i < sizeof(data) / sizeof(*data); ++i) {
            ASSERT(t0.data[i] == data[i] * 2, "Tensor doubled by plus its self.");
        }
    }
    {
        unsigned int s0[]{1, 2, 3, 4};
        // clang-format off
        float d0[]{
            1, 1, 1, 1,
            2, 2, 2, 2,
            3, 3, 3, 3,

            4, 4, 4, 4,
            5, 5, 5, 5,
            6, 6, 6, 6};
        // clang-format on
        unsigned int s1[]{1, 2, 3, 1};
        // clang-format off
        float d1[]{
            6,
            5,
            4,

            3,
            2,
            1};
        // clang-format on

        auto t0 = Tensor4D(s0, d0);
        auto t1 = Tensor4D(s1, d1);
        t0 += t1;
        for (auto i = 0u; i < sizeof(d0) / sizeof(*d0); ++i) {
            ASSERT(t0.data[i] == 7.f, "Every element of t0 should be 7 after adding t1 to it.");
        }
    }
    {
        unsigned int s0[]{1, 2, 3, 4};
        // clang-format off
        double d0[]{
             1,  2,  3,  4,
             5,  6,  7,  8,
             9, 10, 11, 12,

            13, 14, 15, 16,
            17, 18, 19, 20,
            21, 22, 23, 24};
        // clang-format on
        unsigned int s1[]{1, 1, 1, 1};
        double d1[]{1};

        auto t0 = Tensor4D(s0, d0);
        auto t1 = Tensor4D(s1, d1);
        t0 += t1;
        for (auto i = 0u; i < sizeof(d0) / sizeof(*d0); ++i) {
            ASSERT(t0.data[i] == d0[i] + 1, "Every element of t0 should be incremented by 1 after adding t1 to it.");
        }
    }
}

/*
for(size_t j = 3; j >= 0; j--)会报错

这是一个很有趣的问题！让我分析一下为什么 `size_t j` 会导致运行时崩溃，而 `int j` 能通过。

## 问题分析

### 1. 循环条件问题

```cpp
for(size_t j = 3; j >= 0; --j)  // 使用 size_t
```

**关键问题**：`size_t` 是无符号类型，当 `j` 递减到 0 时，再执行 `--j` 会变成 `SIZE_MAX`（一个非常大的正数），导致无限循环！

### 2. 为什么 `int j` 能工作

```cpp
for(int j = 3; j >= 0; --j)  // 使用 int
```

`int` 是有符号类型，当 `j` 递减到 0 时，再执行 `--j` 会变成 -1，循环条件 `j >= 0` 为 false，循环正常结束。

## 具体过程

### size_t 版本（错误）：
1. `j = 3` → 执行循环体
2. `j = 2` → 执行循环体  
3. `j = 1` → 执行循环体
4. `j = 0` → 执行循环体
5. `j = SIZE_MAX` (例如 18446744073709551615) → 执行循环体
6. 无限循环，导致数组越界访问，程序崩溃

### int 版本（正确）：
1. `j = 3` → 执行循环体
2. `j = 2` → 执行循环体
3. `j = 1` → 执行循环体  
4. `j = 0` → 执行循环体
5. `j = -1` → 循环条件 `j >= 0` 为 false，循环结束

## 解决方案

### 方案1：使用 int（推荐）
```cpp
for(int j = 3; j >= 0; --j){
    idx[j] = (i / stride) % shape[j];
    stride *= shape[j];
}
```

### 方案2：修改 size_t 的循环条件
```cpp
for(size_t j = 3; j != SIZE_MAX; --j){
    idx[j] = (i / stride) % shape[j];
    stride *= shape[j];
}
```

### 方案3：使用正向循环
```cpp
for(size_t j = 0; j < 4; ++j){
    idx[3-j] = (i / stride) % shape[3-j];
    stride *= shape[3-j];
}
```

## 总结

这是一个经典的**无符号整数下溢**问题。当无符号数递减到 0 时，再减 1 会变成该类型的最大值，而不是 -1。这就是为什么 `size_t j` 会导致无限循环和程序崩溃的原因。

**建议**：在需要递减循环时，优先使用有符号类型 `int`，或者使用正向循环配合索引计算。
*/