#include "../exercise.h"
#include <vector>

// READ: std::vector <https://zh.cppreference.com/w/cpp/container/vector_bool>
// READ: 模板特化 <https://zh.cppreference.com/w/cpp/language/template_specialization>

// TODO: 将下列 `?` 替换为正确的代码
int main(int argc, char **argv) {
    std::vector<bool> vec(100, true);// TODO: 正确调用构造函数
    ASSERT(vec[0], "Make this assertion pass.");
    ASSERT(vec[99], "Make this assertion pass.");
    ASSERT(vec.size() == 100, "Make this assertion pass.");
    // NOTICE: 平台相关！注意 CI:Ubuntu 上的值。
    std::cout << "sizeof(std::vector<bool>) = " << sizeof(std::vector<bool>) << std::endl;
    ASSERT(sizeof(vec) == sizeof(std::vector<bool>), "Fill in the correct value.");
    {
        vec[20] = false;
        ASSERT(!vec[20], "Fill in `vec[20]` or `!vec[20]`.");
    }
    {
        vec.push_back(false);
        ASSERT(vec.size() == 101, "Fill in the correct value.");
        ASSERT(!vec[100], "Fill in `vec[100]` or `!vec[100]`.");
    }
    {
        auto ref = vec[30];
        ASSERT(ref, "Fill in `ref` or `!ref`");
        ref = false;
        ASSERT(!ref, "Fill in `ref` or `!ref`");
        // THINK: WHAT and WHY?
        ASSERT(!vec[30], "Fill in `vec[30]` or `!vec[30]`.");
    }
    return 0;
}
/*
让我先查看完整的代码来理解这个 `std::vector<bool>` 的特殊行为：


[1 tool called]

## 为什么改变 `ref` 会影响到 `vec[30]`？

这是因为 `std::vector<bool>` 的特殊性质！

### `std::vector<bool>` 的特殊性

`std::vector<bool>` 是 `std::vector` 的**模板特化**，它的行为与其他 `std::vector<T>` 完全不同：

1. **不是真正的 `bool` 容器**：它不存储 `bool` 对象
2. **位压缩存储**：将多个 `bool` 值打包到一个字节中（8个 `bool` 值 = 1字节）
3. **代理对象**：`vec[30]` 返回的不是 `bool&`，而是一个**代理对象**

### 代理对象（Proxy Object）

```cpp
auto ref = vec[30];  // ref 不是 bool&，而是一个代理对象
```

这个代理对象：
- **不是引用**：`ref` 不是 `vec[30]` 的引用
- **是代理**：它知道如何访问和修改 `vec[30]` 对应的位
- **延迟求值**：当你对 `ref` 赋值时，它会修改 `vec[30]` 对应的位

### 具体过程

```cpp
auto ref = vec[30];  // ref 是一个代理对象，指向 vec[30] 的位
ref = false;         // 通过代理对象修改 vec[30] 的位为 false
// 所以 vec[30] 也变成了 false
```

### 为什么这样设计？

**空间效率**：
- 普通 `std::vector<bool>` 每个 `bool` 占 1 字节
- 特化的 `std::vector<bool>` 每个 `bool` 只占 1 位
- 节省 8 倍内存！

### 验证

```cpp
std::vector<bool> vec(100, true);
std::cout << "vec[30] = " << vec[30] << std::endl;  // true

auto ref = vec[30];
ref = false;

std::cout << "vec[30] = " << vec[30] << std::endl;  // false！
```

### 注意事项

这种设计虽然节省内存，但也带来了一些问题：

1. **不是标准容器**：`std::vector<bool>` 不完全符合标准容器的要求
2. **代理对象复杂性**：不能直接获取 `bool&` 引用
3. **性能考虑**：位操作可能比直接内存访问慢

### 替代方案

如果需要真正的 `bool` 容器：
```cpp
std::vector<char> vec(100, 1);  // 使用 char 代替 bool
// 或者
std::deque<bool> vec(100, true);  // deque<bool> 没有特化
```

**总结**：`ref` 是一个代理对象，它知道如何修改 `vec[30]` 对应的位，所以改变 `ref` 会影响到 `vec[30]`。这是 `std::vector<bool>` 特化带来的特殊行为。


https://blog.csdn.net/haolexiao/article/details/56837445
*/