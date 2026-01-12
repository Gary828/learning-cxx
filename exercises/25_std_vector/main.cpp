#include "../exercise.h"
#include <cstring>
#include <vector>

// READ: std::vector <https://zh.cppreference.com/w/cpp/container/vector>

// TODO: 将下列 `?` 替换为正确的代码
int main(int argc, char **argv) {
    {
        std::vector<int> vec{1, 2, 3, 4, 5};
        ASSERT(vec.size() == 5, "Fill in the correct value.");
        // THINK: `std::vector` 的大小是什么意思？与什么有关？
        std::cout << "sizeof(vector<int>) = " << sizeof(std::vector<int>) << std::endl;
        ASSERT(sizeof(vec) == sizeof(std::vector<int>), "Fill in the correct value.");
        int ans[]{1, 2, 3, 4, 5};
        ASSERT(std::memcmp(vec.data(), ans, sizeof(ans)) == 0, "Fill in the correct values.");
    }
    {
        std::vector<double> vec{1, 2, 3, 4, 5};
        {
            ASSERT(vec.size() == 5, "Fill in the correct value.");
            std::cout << "sizeof(vector<double>) = " << sizeof(std::vector<double>) << std::endl;
            ASSERT(sizeof(vec) == sizeof(std::vector<double>), "Fill in the correct value.");
            double ans[]{1, 2, 3, 4, 5};
            ASSERT(std::memcmp(vec.data(), ans, sizeof(ans)) == 0, "Fill in the correct values.");
        }
        {
            vec.push_back(6);
            ASSERT(vec.size() == 6, "Fill in the correct value.");
            ASSERT(sizeof(vec) == sizeof(std::vector<double>), "Fill in the correct value.");
            vec.pop_back();
            ASSERT(vec.size() == 5, "Fill in the correct value.");
            ASSERT(sizeof(vec) == sizeof(std::vector<double>), "Fill in the correct value.");
        }
        {
            vec[4] = 6;
            ASSERT(vec[0] == 1, "Fill in the correct value.");
            ASSERT(vec[1] == 2, "Fill in the correct value.");
            ASSERT(vec[2] == 3, "Fill in the correct value.");
            ASSERT(vec[3] == 4, "Fill in the correct value.");
            ASSERT(vec[4] == 6, "Fill in the correct value.");
        }
        {
            // THINK: `std::vector` 插入删除的时间复杂度是什么？
            vec.insert(vec.begin() + 1, 1.5);
            ASSERT((vec == std::vector<double>{1, 1.5, 2, 3, 4, 6}), "Make this assertion pass.");
            vec.erase(vec.begin() + 3);
            ASSERT((vec == std::vector<double>{1, 1.5, 2, 4, 6}), "Make this assertion pass.");
        } /*std::vector::insert(pos, value) 需要 pos 是迭代器
            std::vector::erase(pos) 需要 pos 是迭代器
            使用 vec.begin() + index 来获取指定位置的迭代器
            这是C++ STL容器的通用设计模式：使用迭代器而不是索引*/
        {
            vec.shrink_to_fit();
            ASSERT(vec.capacity() == 5, "Fill in the correct value.");
            vec.clear();
            ASSERT(vec.empty(), "`vec` is empty now.");
            ASSERT(vec.size() == 0, "Fill in the correct value.");
            ASSERT(vec.capacity() == 5, "Fill in the correct value.");
        }
    }
    {
        std::vector<char> vec(48, 'z'); // TODO: 调用正确的构造函数
        ASSERT(vec[0] == 'z', "Make this assertion pass.");
        ASSERT(vec[47] == 'z', "Make this assertion pass.");
        ASSERT(vec.size() == 48, "Make this assertion pass.");
        std::cout << "sizeof(vector<char>) = " << sizeof(std::vector<char>) << std::endl;
        ASSERT(sizeof(vec) == sizeof(std::vector<char>), "Fill in the correct value.");
        {
            auto capacity = vec.capacity();
            vec.resize(16);
            ASSERT(vec.size() == 16, "Fill in the correct value.");
            ASSERT(vec.capacity() == 48, "Fill in a correct identifier.");
        }
        {
            vec.reserve(256);
            ASSERT(vec.size() == 16, "Fill in the correct value.");
            ASSERT(vec.capacity() == 256, "Fill in the correct value.");
        }
        {
            vec.push_back('a');
            vec.push_back('b');
            vec.push_back('c');
            vec.push_back('d');
            ASSERT(vec.size() == 20, "Fill in the correct value.");
            ASSERT(vec.capacity() == 256, "Fill in the correct value.");
            ASSERT(vec[15] == 'z', "Fill in the correct value.");
            ASSERT(vec[16] == 'a', "Fill in the correct value.");
            ASSERT(vec[17] == 'b', "Fill in the correct value.");
            ASSERT(vec[18] == 'c', "Fill in the correct value.");
            ASSERT(vec[19] == 'd', "Fill in the correct value.");
        }
    }

    return 0;
}

/*
这是一个很好的问题！让我解释为什么 `vec.clear()` 后 `capacity()` 仍然是 5。

## `clear()` 和 `capacity()` 的区别

### `clear()` 的作用
- **只清空元素**：将 `size()` 设为 0
- **不释放内存**：`capacity()` 保持不变
- **不重新分配**：底层数组仍然存在

### `capacity()` 的含义
- 表示当前分配的内存能容纳多少个元素
- 只有在重新分配内存时才会改变
- `clear()` 不会触发重新分配

## 代码执行流程分析

让我查看完整的上下文来理解这个过程：


[1 tool called]

## 执行过程分析

1. **初始状态**：`vec` 有 5 个元素 `{1, 2, 3, 4, 5}`
2. **插入操作**：`vec.insert(vec.begin() + 1, 1.5)` → `{1, 1.5, 2, 3, 4, 5}` (6个元素)
3. **删除操作**：`vec.erase(vec.begin() + 3)` → `{1, 1.5, 2, 4, 5}` (5个元素)
4. **`shrink_to_fit()`**：将容量收缩到刚好容纳当前元素，所以 `capacity() == 5`
5. **`clear()`**：清空元素，但**不改变容量**，所以 `capacity()` 仍然是 5

## 为什么这样设计？

### 性能考虑
- **避免频繁内存分配**：如果 `clear()` 释放内存，下次添加元素时又要重新分配
- **保持内存池**：为后续操作预留空间，提高性能

### 内存管理策略
```cpp
std::vector<int> vec;
vec.reserve(1000);  // 预分配1000个元素的空间
vec.push_back(1);   // capacity = 1000, size = 1
vec.clear();        // capacity = 1000, size = 0
// 内存仍然分配着，可以快速添加元素
```

## 如何真正释放内存？

如果需要释放内存，有几种方法：

### 方法1：使用 `shrink_to_fit()` + `clear()`
```cpp
vec.clear();
vec.shrink_to_fit();  // 在clear()之后调用
```

### 方法2：交换空向量
```cpp
std::vector<double>().swap(vec);  // 与空向量交换
```

### 方法3：重新赋值
```cpp
vec = std::vector<double>();  // 重新赋值
```

## 总结

`clear()` 只清空元素，不释放内存，这是 `std::vector` 的设计特点。这样做是为了性能优化，避免频繁的内存分配和释放。如果需要释放内存，需要额外调用 `shrink_to_fit()` 或使用其他方法。


这是一个很好的问题！让我解释为什么 `vec.clear()` 后 `capacity()` 仍然是 5。

## `clear()` 和 `capacity()` 的区别

### `clear()` 的作用
- **只清空元素**：将 `size()` 设为 0
- **不释放内存**：`capacity()` 保持不变
- **不重新分配**：底层数组仍然存在

### `capacity()` 的含义
- 表示当前分配的内存能容纳多少个元素
- 只有在重新分配内存时才会改变
- `clear()` 不会触发重新分配

## 代码执行流程分析

让我查看完整的上下文来理解这个过程：


[1 tool called]

## 执行过程分析

1. **初始状态**：`vec` 有 5 个元素 `{1, 2, 3, 4, 5}`
2. **插入操作**：`vec.insert(vec.begin() + 1, 1.5)` → `{1, 1.5, 2, 3, 4, 5}` (6个元素)
3. **删除操作**：`vec.erase(vec.begin() + 3)` → `{1, 1.5, 2, 4, 5}` (5个元素)
4. **`shrink_to_fit()`**：将容量收缩到刚好容纳当前元素，所以 `capacity() == 5`
5. **`clear()`**：清空元素，但**不改变容量**，所以 `capacity()` 仍然是 5

## 为什么这样设计？

### 性能考虑
- **避免频繁内存分配**：如果 `clear()` 释放内存，下次添加元素时又要重新分配
- **保持内存池**：为后续操作预留空间，提高性能

### 内存管理策略
```cpp
std::vector<int> vec;
vec.reserve(1000);  // 预分配1000个元素的空间
vec.push_back(1);   // capacity = 1000, size = 1
vec.clear();        // capacity = 1000, size = 0
// 内存仍然分配着，可以快速添加元素
```

## 如何真正释放内存？

如果需要释放内存，有几种方法：

### 方法1：使用 `shrink_to_fit()` + `clear()`
```cpp
vec.clear();
vec.shrink_to_fit();  // 在clear()之后调用
```

### 方法2：交换空向量
```cpp
std::vector<double>().swap(vec);  // 与空向量交换
```

### 方法3：重新赋值
```cpp
vec = std::vector<double>();  // 重新赋值
```

## 总结

`clear()` 只清空元素，不释放内存，这是 `std::vector` 的设计特点。这样做是为了性能优化，避免频繁的内存分配和释放。如果需要释放内存，需要额外调用 `shrink_to_fit()` 或使用其他方法。
*/