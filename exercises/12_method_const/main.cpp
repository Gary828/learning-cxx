#include "../exercise.h"

// READ: 有 cv 限定符的成员函数 <https://zh.cppreference.com/w/cpp/language/member_functions>

struct Fibonacci {
    int numbers[11];
    // TODO: 修改方法签名和实现，使测试通过
    int get(int i) const {
        return numbers[i];
    }
};

int main(int argc, char **argv) {
    Fibonacci constexpr FIB{{0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55}};
    ASSERT(FIB.get(10) == 55, "fibonacci(10) should be 55");
    std::cout << "fibonacci(10) = " << FIB.get(10) << std::endl;
    return 0;
}
/*
我来解释这个编译错误的原因和解决方案。
## 错误分析
### 1. 错误信息解读
```
error: 'this' argument to member function 'get' has type 'const Fibonacci', but function is not marked const
```
这个错误的意思是：
- `FIB` 是一个 `const` 对象
- `get` 方法没有标记为 `const`
- 不能在 `const` 对象上调用非 `const` 方法
### 2. 问题根源
```cpp
Fibonacci constexpr FIB{{0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55}};
//     ^^^^^^^^
//     const 对象
```

`FIB` 被声明为 `const`，意味着：
- 对象的内容不能被修改
- 只能调用 `const` 成员函数

```cpp
int get(int i) {
//  ^^^ 没有 const 限定符
    return numbers[i];
}
```

`get` 方法没有 `const` 限定符，意味着：
- 编译器认为这个方法可能会修改对象
- 不能在 `const` 对象上调用

## 解决方案

需要将 `get` 方法标记为 `const`：

```cpp
struct Fibonacci {
    int numbers[11];
    // 修正：添加 const 限定符
    int get(int i) const {  // 添加 const
        return numbers[i];
    }
};
```

## 完整的修正代码

```cpp
#include "../exercise.h"

struct Fibonacci {
    int numbers[11];
    // 修正：添加 const 限定符
    int get(int i) const {
        return numbers[i];
    }
};

int main(int argc, char **argv) {
    Fibonacci constexpr FIB{{0, 1, 1, 2, 3, 5, 8, 13, 21, 34, 55}};
    ASSERT(FIB.get(10) == 55, "fibonacci(10) should be 55");
    std::cout << "fibonacci(10) = " << FIB.get(10) << std::endl;
    return 0;
}
```

## const 成员函数详解

### 1. 语法
```cpp
返回类型 函数名(参数列表) const;
```

### 2. 含义
- `const` 成员函数承诺**不会修改对象的状态**
- 在 `const` 成员函数中，`this` 指针是 `const` 的
- 只能调用其他 `const` 成员函数
- 不能修改成员变量（除非标记为 `mutable`）

### 3. 为什么需要 const 成员函数？

```cpp
const Fibonacci fib{...};
fib.get(10);  // 需要 const 版本的 get 方法
```

如果没有 `const` 版本的 `get`，就无法在 `const` 对象上调用。

### 4. 方法重载

C++ 允许同时提供 `const` 和非 `const` 版本：

```cpp
struct Example {
    int get() const {        // const 版本
        return value;
    }
    
    int& get() {             // 非 const 版本
        return value;
    }
    
private:
    int value;
};
```

## 关键理解点

1. **const 正确性**：const 对象只能调用 const 成员函数
2. **方法设计**：不修改对象状态的方法应该标记为 const
3. **编译器检查**：编译器会检查 const 正确性，防止意外修改
4. **接口设计**：const 成员函数提供了更好的接口设计

## 为什么这样设计？

1. **类型安全**：防止在 const 对象上意外修改数据
2. **接口清晰**：明确哪些操作会修改对象，哪些不会
3. **优化机会**：编译器可以对 const 成员函数进行更好的优化
4. **代码可读性**：让代码的意图更加明确

这个例子很好地展示了 C++ 中 const 正确性的重要性，以及如何正确设计 const 成员函数。
*/