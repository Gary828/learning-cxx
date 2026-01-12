#include "../exercise.h"
#include <string>

// READ: 字符串 <https://zh.cppreference.com/w/cpp/string/basic_string>

int main(int argc, char **argv) {
    // READ: 字符串字面量 <https://zh.cppreference.com/w/cpp/string/basic_string/operator%22%22s>
    using namespace std::string_literals;
    auto hello = "Hello"s;
    auto world = "world";
    // READ: `decltype` 表达式 <https://zh.cppreference.com/w/cpp/language/decltype>
    // READ: `std::is_same_v` 元编程判别 <https://zh.cppreference.com/w/cpp/types/is_same>
    ASSERT((std::is_same_v<decltype(hello), std::string>), "Fill in the missing type.");
    ASSERT((std::is_same_v<decltype(world), const char*>), "Fill in the missing type.");
    // TODO: 将 `?` 替换为正确的字符串
    ASSERT(hello + ", " + world + '!' == "Hello, world!", "Fill in the missing string.");
    return 0;
}
/*
让我详细解释这段代码，特别是那两行 ASSERT 语句：

## 代码整体分析

### 1. 字符串字面量处理
```cpp
using namespace std::string_literals;
auto hello = "Hello"s;
auto world = "world";
```

- **`std::string_literals`**：C++14 引入的命名空间，提供字符串字面量后缀
- **`"Hello"s`**：`s` 后缀将 C 风格字符串转换为 `std::string`
- **`"world"`**：没有后缀，保持为 C 风格字符串 `const char*`

### 2. 类型推导结果
- **`hello`** 的类型：`std::string`
- **`world`** 的类型：`const char*`

## 关键 ASSERT 语句详解

### `decltype` 表达式
```cpp
decltype(hello)  // 获取 hello 的声明类型
decltype(world)  // 获取 world 的声明类型
```

- **`decltype`**：C++11 引入的类型推导关键字
- **作用**：在编译时获取表达式的类型，不执行表达式
- **结果**：
  - `decltype(hello)` → `std::string`
  - `decltype(world)` → `const char*`

### `std::is_same_v` 元编程判别
```cpp
std::is_same_v<decltype(hello), std::string>
```

- **`std::is_same_v`**：C++17 引入的模板变量
- **作用**：在编译时检查两个类型是否完全相同
- **语法**：`std::is_same_v<T, U>` 等价于 `std::is_same<T, U>::value`
- **返回值**：`true` 如果类型相同，`false` 如果不同

### 完整的 ASSERT 分析

```cpp
ASSERT((std::is_same_v<decltype(hello), std::string>), "Fill in the missing type.");
```

**分解过程**：
1. `decltype(hello)` → `std::string`
2. `std::is_same_v<std::string, std::string>` → `true`
3. `ASSERT(true, ...)` → 通过

```cpp
ASSERT((std::is_same_v<decltype(world), const char*>), "Fill in the missing type.");
```

**分解过程**：
1. `decltype(world)` → `const char*`
2. `std::is_same_v<const char*, const char*>` → `true`
3. `ASSERT(true, ...)` → 通过

## 为什么需要括号？

```cpp
ASSERT((std::is_same_v<...>), ...)
//      ^                    ^
//      这些括号是必需的
```

**原因**：`ASSERT` 宏可能使用逗号作为参数分隔符，而 `std::is_same_v<T, U>` 中的逗号会被误解析。括号确保整个表达式被当作一个参数。

## 实际应用场景

这种类型检查在模板编程中非常有用：

```cpp
template<typename T>
void process(T&& value) {
    if constexpr (std::is_same_v<std::decay_t<T>, std::string>) {
        // 处理 std::string
    } else if constexpr (std::is_same_v<std::decay_t<T>, const char*>) {
        // 处理 C 风格字符串
    }
}
```

## 总结

这两行 ASSERT 的作用是：
1. **验证类型推导**：确保 `auto` 推导出正确的类型
2. **编译时检查**：在编译时验证类型，而不是运行时
3. **元编程示例**：展示如何使用 `decltype` 和 `std::is_same_v` 进行类型检查

这是现代 C++ 中类型安全和元编程的典型应用！
*/