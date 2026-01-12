#include "../exercise.h"

// READ: 函数模板 <https://zh.cppreference.com/w/cpp/language/function_template>
// TODO: 将这个函数模板化
template<typename T>
T plus(T a, T b) {
    return a + b;
}

int main(int argc, char **argv) {
    ASSERT(plus(1, 2) == 3, "Plus two int");
    ASSERT(plus(1u, 2u) == 3u, "Plus two unsigned int");

    // THINK: 浮点数何时可以判断 ==？何时必须判断差值？
    /*浮点数精度问题详解
1. 为什么 0.1 + 0.2 != 0.3？
二进制表示问题：

*/
    ASSERT(plus(1.25f, 2.5f) == 3.75f, "Plus two float");
    ASSERT(plus(1.25, 2.5) == 3.75, "Plus two double");
    // TODO: 修改判断条件使测试通过
    // ASSERT(plus(0.1, 0.2) == 0.3, "How to make this pass?");
    constexpr double EPSILON = 1e-6;
    ASSERT(std::fabs(plus(0.1, 0.2) - 0.3) < EPSILON, "How to make this pass?");
    return 0;
}

/*
我来详细解释这份关于函数模板的代码，这是 C++ 泛型编程的核心概念。

## 代码结构分析

### 1. 函数模板定义
```cpp
template<typename T>
T plus(T a, T b) {
    return a + b;
}
```

### 2. 测试用例
- 整数类型测试
- 浮点数类型测试
- 浮点数精度问题处理

## 函数模板详解

### 1. 模板语法
```cpp
template<typename T>  // 模板参数声明
T plus(T a, T b) {    // 函数定义
    return a + b;
}
```

**关键组成部分**：
- `template<typename T>`：模板声明，`T` 是类型参数
- `T`：占位符类型，编译器会根据调用时传入的参数类型推导
- `typename`：关键字，表示 `T` 是一个类型

### 2. 模板实例化过程

当编译器遇到函数调用时，会根据参数类型自动生成对应的函数：

```cpp
plus(1, 2)        // 生成 int plus(int, int)
plus(1u, 2u)      // 生成 unsigned int plus(unsigned int, unsigned int)
plus(1.25f, 2.5f) // 生成 float plus(float, float)
plus(1.25, 2.5)   // 生成 double plus(double, double)
```

## 测试用例分析

### 1. 整数类型测试
```cpp
ASSERT(plus(1, 2) == 3, "Plus two int");
ASSERT(plus(1u, 2u) == 3u, "Plus two unsigned int");
```

**执行过程**：
- `plus(1, 2)`：编译器推导 `T = int`，生成 `int plus(int, int)`
- `plus(1u, 2u)`：编译器推导 `T = unsigned int`，生成 `unsigned int plus(unsigned int, unsigned int)`

**结果**：都能正确计算并返回期望值。

### 2. 浮点数类型测试
```cpp
ASSERT(plus(1.25f, 2.5f) == 3.75f, "Plus two float");
ASSERT(plus(1.25, 2.5) == 3.75, "Plus two double");
```

**执行过程**：
- `plus(1.25f, 2.5f)`：编译器推导 `T = float`
- `plus(1.25, 2.5)`：编译器推导 `T = double`

**结果**：这些测试能通过，因为 1.25 + 2.5 = 3.75 是精确的。

### 3. 浮点数精度问题
```cpp
// 原始代码（会失败）
// ASSERT(plus(0.1, 0.2) == 0.3, "How to make this pass?");

// 修正代码
constexpr double EPSILON = 1e-6;
ASSERT(std::fabs(plus(0.1, 0.2) - 0.3) < EPSILON, "How to make this pass?");
```

## 浮点数精度问题详解

### 1. 为什么 `0.1 + 0.2 != 0.3`？

**二进制表示问题**：
```cpp
0.1 的二进制表示：0.0001100110011001100110011001100110011001100110011001101...
0.2 的二进制表示：0.001100110011001100110011001100110011001100110011001101...
0.3 的二进制表示：0.010011001100110011001100110011001100110011001100110011...
```

**实际计算结果**：
```cpp
0.1 + 0.2 = 0.30000000000000004  // 不是精确的 0.3
```

### 2. 解决方案：使用容差比较

```cpp
constexpr double EPSILON = 1e-6;  // 定义容差
ASSERT(std::fabs(plus(0.1, 0.2) - 0.3) < EPSILON, "How to make this pass?");
```

**工作原理**：
- `plus(0.1, 0.2)` 返回 `0.30000000000000004`
- `0.30000000000000004 - 0.3 = 0.00000000000000004`
- `std::fabs(0.00000000000000004) = 0.00000000000000004`
- `0.00000000000000004 < 1e-6` 为 `true`

## 模板的优势

### 1. 代码复用
```cpp
// 不需要为每种类型写不同的函数
int plus_int(int a, int b) { return a + b; }
float plus_float(float a, float b) { return a + b; }
double plus_double(double a, double b) { return a + b; }

// 一个模板函数就能处理所有类型
template<typename T>
T plus(T a, T b) { return a + b; }
```

### 2. 类型安全
```cpp
plus(1, 2.5);  // 编译错误：类型不匹配
plus<int>(1, 2.5);  // 显式指定类型，可能丢失精度
```

### 3. 编译时优化
```cpp
plus(1, 2);  // 编译时可能被优化为直接返回 3
```

## 浮点数比较的最佳实践

### 1. 绝对容差比较
```cpp
constexpr double EPSILON = 1e-9;
bool isEqual(double a, double b) {
    return std::fabs(a - b) < EPSILON;
}
```

### 2. 相对容差比较
```cpp
bool isEqual(double a, double b, double relTol = 1e-9) {
    return std::fabs(a - b) <= relTol * std::max(std::fabs(a), std::fabs(b));
}
```

### 3. 混合容差比较
```cpp
bool isEqual(double a, double b, double absTol = 1e-9, double relTol = 1e-9) {
    double diff = std::fabs(a - b);
    return diff <= absTol || diff <= relTol * std::max(std::fabs(a), std::fabs(b));
}
```

## 模板的扩展应用

### 1. 多类型参数
```cpp
template<typename T, typename U>
auto plus(T a, U b) -> decltype(a + b) {
    return a + b;
}
```

### 2. 非类型参数
```cpp
template<int N>
int multiply(int x) {
    return x * N;
}
```

### 3. 模板特化
```cpp
template<>
std::string plus<std::string>(std::string a, std::string b) {
    return a + b;  // 字符串连接
}
```

## 执行流程总结

```
1. 编译器遇到 plus(1, 2)
   → 推导 T = int
   → 生成 int plus(int, int)
   → 返回 3

2. 编译器遇到 plus(1u, 2u)
   → 推导 T = unsigned int
   → 生成 unsigned int plus(unsigned int, unsigned int)
   → 返回 3u

3. 编译器遇到 plus(1.25f, 2.5f)
   → 推导 T = float
   → 生成 float plus(float, float)
   → 返回 3.75f

4. 编译器遇到 plus(0.1, 0.2)
   → 推导 T = double
   → 生成 double plus(double, double)
   → 返回 0.30000000000000004
   → 通过容差比较验证
```

## 总结

这个例子展示了：

1. **函数模板的基本语法**：`template<typename T>`
2. **类型推导**：编译器自动推导模板参数类型
3. **代码复用**：一个模板函数处理多种类型
4. **浮点数精度问题**：二进制表示导致的精度误差
5. **容差比较**：处理浮点数比较的正确方法
6. **模板的优势**：类型安全、代码复用、编译时优化

函数模板是 C++ 泛型编程的基础，理解它对掌握现代 C++ 编程非常重要。



这是一个非常好的问题！让我详细解释为什么 `1.25f + 2.5f == 3.75f` 没有精度问题，而 `0.1 + 0.2` 却有精度问题。

## 浮点数表示原理

### 1. IEEE 754 标准
浮点数使用 IEEE 754 标准表示，分为三个部分：
- **符号位**：1 位
- **指数位**：8 位（float）或 11 位（double）
- **尾数位**：23 位（float）或 52 位（double）

### 2. 二进制表示规则
浮点数 = (-1)^符号位 × (1 + 尾数) × 2^(指数 - 偏移值)

## 具体分析

### 1. `1.25f` 的二进制表示

```
1.25 = 1 + 0.25 = 1 + 1/4 = 1 + 1/2²
```

**二进制表示**：
- 整数部分：1 = 1₂
- 小数部分：0.25 = 0.01₂（因为 0.25 = 1/4 = 1/2²）

所以 `1.25 = 1.01₂`

**IEEE 754 格式**：
- 符号位：0（正数）
- 指数：127 + 0 = 127 = 01111111₂
- 尾数：01000000000000000000000₂（去掉前导1）

### 2. `2.5f` 的二进制表示

```
2.5 = 2 + 0.5 = 2 + 1/2 = 10₂ + 0.1₂ = 10.1₂
```

**IEEE 754 格式**：
- 符号位：0（正数）
- 指数：127 + 1 = 128 = 10000000₂
- 尾数：01000000000000000000000₂

### 3. `3.75f` 的二进制表示

```
3.75 = 3 + 0.75 = 3 + 3/4 = 11₂ + 0.11₂ = 11.11₂
```

**IEEE 754 格式**：
- 符号位：0（正数）
- 指数：127 + 1 = 128 = 10000000₂
- 尾数：11100000000000000000000₂

## 为什么没有精度问题？

### 1. 精确的二进制表示
```cpp
1.25f = 1.01₂ × 2⁰
2.5f  = 1.01₂ × 2¹
3.75f = 1.11₂ × 2¹
```

**计算过程**：
```
1.25f + 2.5f = 1.01₂ × 2⁰ + 1.01₂ × 2¹
             = 1.01₂ × 2⁰ + 10.1₂ × 2⁰
             = 1.01₂ + 10.1₂
             = 11.11₂
             = 3.75f
```

### 2. 关键原因
- **1.25** 和 **2.5** 都是 2 的幂次组合
- 在二进制中，这些数可以精确表示
- 加法运算结果也是精确的

## 对比：为什么 `0.1 + 0.2` 有精度问题？

### 1. `0.1` 的二进制表示
```
0.1 = 1/10 = 0.0001100110011001100110011001100110011001100110011001101...
```

**问题**：`0.1` 在二进制中是无限循环小数！

### 2. `0.2` 的二进制表示
```
0.2 = 2/10 = 0.001100110011001100110011001100110011001100110011001101...
```

**问题**：`0.2` 在二进制中也是无限循环小数！

### 3. 实际存储
由于浮点数位数有限，只能存储有限位：
```cpp
0.1 ≈ 0.1000000000000000055511151231257827021181583404541015625
0.2 ≈ 0.200000000000000011102230246251565404236316680908203125
```

**计算结果**：
```cpp
0.1 + 0.2 ≈ 0.3000000000000000444089209850062616169452667236328125
```

## 数学原理

### 1. 十进制转二进制
一个十进制小数能精确转换为二进制，当且仅当：
- 分母只包含 2 的幂次因子

**例子**：
- `1.25 = 5/4 = 5/2²` ✅ 精确
- `2.5 = 5/2 = 5/2¹` ✅ 精确
- `0.1 = 1/10 = 1/(2×5)` ❌ 不精确（包含因子5）

### 2. 精确表示的条件
```cpp
// 这些数可以精确表示
1.0f, 0.5f, 0.25f, 0.125f, 0.0625f, ...
2.0f, 1.0f, 0.5f, 0.25f, 0.125f, ...
3.0f, 1.5f, 0.75f, 0.375f, 0.1875f, ...

// 这些数不能精确表示
0.1f, 0.2f, 0.3f, 0.4f, 0.6f, 0.7f, 0.8f, 0.9f
```

## 实际验证

### 1. 测试代码
```cpp
#include <iostream>
#include <iomanip>

int main() {
    float a = 1.25f;
    float b = 2.5f;
    float c = 3.75f;
    float sum = a + b;
    
    std::cout << std::setprecision(20);
    std::cout << "1.25f = " << a << std::endl;
    std::cout << "2.5f = " << b << std::endl;
    std::cout << "3.75f = " << c << std::endl;
    std::cout << "1.25f + 2.5f = " << sum << std::endl;
    std::cout << "sum == 3.75f: " << (sum == c) << std::endl;
    
    return 0;
}
```

### 2. 预期输出
```
1.25f = 1.25
2.5f = 2.5
3.75f = 3.75
1.25f + 2.5f = 3.75
sum == 3.75f: 1
```

## 总结

`1.25f + 2.5f == 3.75f` 没有精度问题的原因：

1. **数学特性**：这些数都是 2 的幂次组合，在二进制中可以精确表示
2. **IEEE 754 表示**：浮点数格式能够精确存储这些值
3. **运算精确性**：加法运算结果也是精确的
4. **对比**：`0.1` 和 `0.2` 包含非 2 的幂次因子，无法精确表示

这就是为什么在处理浮点数时，我们需要使用容差比较而不是直接相等比较的原因。
*/