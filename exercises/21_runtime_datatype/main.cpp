#include "../exercise.h"
#include <cmath>

enum class DataType {
    Float,
    Double,
};

/// @brief Tagged union 即标签化联合体，是联合体的一种常见应用。
///        Rust enum 在实现上就是标签化联合体。
struct TaggedUnion {
    DataType type;
    // NOTICE: struct/union 可以相互任意嵌套。
    union {
        float f;
        double d;
    };
};

// TODO: 将这个函数模板化用于 sigmoid_dyn
template<typename T>
T sigmoid(T x) {
    return 1 / (1 + std::exp(-x));
}

TaggedUnion sigmoid_dyn(TaggedUnion x) {
    TaggedUnion ans{x.type};
    // TODO: 根据 type 调用 sigmoid
    switch(x.type){
        case  DataType::Float:
            ans.f = sigmoid(x.f);
            break;
        case DataType::Double:
            ans.d = sigmoid(x.d);
            break;
    }
    return ans;
}

// ---- 不要修改以下代码 ----
int main(int argc, char **argv) {
    TaggedUnion xf{DataType::Float};
    xf.f = 5.f;
    auto yf = sigmoid_dyn(xf);
    ASSERT(yf.type == DataType::Float, "type mismatch");
    ASSERT(yf.f == 1 / (1 + std::exp(-5.f)), "sigmoid float");

    TaggedUnion xd{DataType::Double};
    xd.d = 5.0;
    auto yd = sigmoid_dyn(xd);
    ASSERT(yd.type == DataType::Double, "type mismatch");
    ASSERT(yd.d == 1 / (1 + std::exp(-5.0)), "sigmoid double");
    return 0;
}

/*
我来详细解释这份关于运行时数据类型和标签化联合体的代码。

## 代码结构分析

### 1. 枚举类型定义
```cpp
enum class DataType {
    Float,
    Double,
};
```

### 2. 标签化联合体（Tagged Union）
```cpp
struct TaggedUnion {
    DataType type;  // 标签：指示当前存储的数据类型
    union {         // 联合体：存储实际数据
        float f;
        double d;
    };
};
```

### 3. 函数模板和动态类型处理
```cpp
template<typename T>
T sigmoid(T x) { ... }

TaggedUnion sigmoid_dyn(TaggedUnion x) { ... }
```

## 核心概念详解

### 1. 标签化联合体（Tagged Union）

**定义**：结合了枚举标签和联合体的数据结构，用于在运行时存储不同类型的值。

**结构分析**：
```cpp
struct TaggedUnion {
    DataType type;  // 标签：4字节，指示当前使用的类型
    union {         // 联合体：共享内存空间
        float f;    // 4字节
        double d;   // 8字节
    };              // 总大小：max(4, 8) = 8字节 + 4字节 = 12字节
};
```

**内存布局**：
```
+--------+--------+--------+--------+
|  type  |        union data        |
| (4字节) |      (8字节)            |
+--------+--------+--------+--------+
```

### 2. 联合体（Union）特性

**共享内存**：
```cpp
union {
    float f;   // 4字节
    double d;  // 8字节
};
```

- 所有成员共享同一块内存
- 同时只能存储一个成员的值
- 大小等于最大成员的大小

**使用示例**：
```cpp
TaggedUnion tu;
tu.type = DataType::Float;
tu.f = 3.14f;  // 现在存储的是 float 值

tu.type = DataType::Double;
tu.d = 3.14159;  // 现在存储的是 double 值，覆盖了 float
```

## 函数实现分析

### 1. 函数模板 `sigmoid`

```cpp
template<typename T>
T sigmoid(T x) {
    return 1 / (1 + std::exp(-x));
}
```

**功能**：计算 sigmoid 函数值
**数学公式**：σ(x) = 1 / (1 + e^(-x))
**特点**：
- 模板函数，支持任意数值类型
- 编译时类型推导
- 类型安全

### 2. 动态类型处理函数 `sigmoid_dyn`

```cpp
TaggedUnion sigmoid_dyn(TaggedUnion x) {
    TaggedUnion ans{x.type};  // 创建结果，保持相同类型
    switch(x.type){
        if(x.type == DataType::Float){      // 错误：应该是 case
            ans.f = sigmoid(x.f);
        } else if(x.type == DataType::Double){  // 错误：应该是 case
            ans.d = sigmoid(x.d);
        }
        default:
            throw std::runtime_error("Invalid type");
    }
    return ans;
}
```

**问题分析**：当前代码有语法错误，正确的实现应该是：

```cpp
TaggedUnion sigmoid_dyn(TaggedUnion x) {
    TaggedUnion ans{x.type};  // 创建结果，保持相同类型
    switch(x.type){
        case DataType::Float:     // 修正：使用 case
            ans.f = sigmoid(x.f);
            break;
        case DataType::Double:    // 修正：使用 case
            ans.d = sigmoid(x.d);
            break;
        default:
            throw std::runtime_error("Invalid type");
    }
    return ans;
}
```

## 执行流程分析

### 1. Float 类型处理
```cpp
TaggedUnion xf{DataType::Float};
xf.f = 5.f;
auto yf = sigmoid_dyn(xf);
```

**执行过程**：
1. 创建 `TaggedUnion` 对象，类型为 `Float`
2. 设置 `f` 成员为 `5.0f`
3. 调用 `sigmoid_dyn`：
   - 检查 `x.type == DataType::Float`
   - 调用 `sigmoid(x.f)` 计算 sigmoid(5.0f)
   - 将结果存储在 `ans.f` 中
4. 返回结果

### 2. Double 类型处理
```cpp
TaggedUnion xd{DataType::Double};
xd.d = 5.0;
auto yd = sigmoid_dyn(xd);
```

**执行过程**：
1. 创建 `TaggedUnion` 对象，类型为 `Double`
2. 设置 `d` 成员为 `5.0`
3. 调用 `sigmoid_dyn`：
   - 检查 `x.type == DataType::Double`
   - 调用 `sigmoid(x.d)` 计算 sigmoid(5.0)
   - 将结果存储在 `ans.d` 中
4. 返回结果

## 设计模式：类型擦除（Type Erasure）

### 1. 概念
- **编译时多态**：模板函数 `sigmoid<T>`
- **运行时多态**：标签化联合体 `TaggedUnion`

### 2. 优势
```cpp
// 编译时：类型安全，性能最优
template<typename T>
T sigmoid(T x) { ... }

// 运行时：类型信息丢失，需要标签恢复
TaggedUnion sigmoid_dyn(TaggedUnion x) { ... }
```

### 3. 应用场景
- 需要存储不同类型的数据
- 运行时类型信息丢失
- 需要根据类型执行不同操作

## 内存管理

### 1. 联合体内存使用
```cpp
TaggedUnion tu;
tu.type = DataType::Float;
tu.f = 3.14f;  // 使用前4字节

tu.type = DataType::Double;
tu.d = 3.14159;  // 使用全部8字节，覆盖float数据
```

### 2. 类型安全
```cpp
// 危险：类型不匹配
TaggedUnion tu;
tu.type = DataType::Float;
tu.d = 3.14;  // 错误：类型标签是Float，但使用了Double成员
```

## 与 Rust 枚举的对比

### 1. Rust 枚举
```rust
enum DataType {
    Float(f32),
    Double(f64),
}

impl DataType {
    fn sigmoid(self) -> Self {
        match self {
            DataType::Float(x) => DataType::Float(1.0 / (1.0 + (-x).exp())),
            DataType::Double(x) => DataType::Double(1.0 / (1.0 + (-x).exp())),
        }
    }
}
```

### 2. C++ 实现
```cpp
struct TaggedUnion {
    DataType type;
    union { float f; double d; };
};

TaggedUnion sigmoid_dyn(TaggedUnion x) {
    // 手动类型检查和转换
}
```

## 完整修正代码

```cpp
#include "../exercise.h"
#include <cmath>

enum class DataType {
    Float,
    Double,
};

struct TaggedUnion {
    DataType type;
    union {
        float f;
        double d;
    };
};

template<typename T>
T sigmoid(T x) {
    return 1 / (1 + std::exp(-x));
}

TaggedUnion sigmoid_dyn(TaggedUnion x) {
    TaggedUnion ans{x.type};
    switch(x.type){
        case DataType::Float:
            ans.f = sigmoid(x.f);
            break;
        case DataType::Double:
            ans.d = sigmoid(x.d);
            break;
        default:
            throw std::runtime_error("Invalid type");
    }
    return ans;
}

int main(int argc, char **argv) {
    TaggedUnion xf{DataType::Float};
    xf.f = 5.f;
    auto yf = sigmoid_dyn(xf);
    ASSERT(yf.type == DataType::Float, "type mismatch");
    ASSERT(yf.f == 1 / (1 + std::exp(-5.f)), "sigmoid float");

    TaggedUnion xd{DataType::Double};
    xd.d = 5.0;
    auto yd = sigmoid_dyn(xd);
    ASSERT(yd.type == DataType::Double, "type mismatch");
    ASSERT(yd.d == 1 / (1 + std::exp(-5.0)), "sigmoid double");
    return 0;
}
```

## 总结

这个例子展示了：

1. **标签化联合体**：结合枚举和联合体实现运行时类型存储
2. **类型擦除**：在运行时处理编译时类型信息
3. **函数模板**：编译时多态的实现
4. **动态类型处理**：根据标签执行不同操作
5. **内存效率**：联合体共享内存空间
6. **类型安全**：通过标签确保正确的类型使用

这是 C++ 中实现类似 Rust 枚举功能的一种方法，虽然不如 Rust 优雅，但提供了更多的控制权。
*/