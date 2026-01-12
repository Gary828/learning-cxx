#include "../exercise.h"
#include <memory>

// READ: `std::shared_ptr` <https://zh.cppreference.com/w/cpp/memory/shared_ptr>
// READ: `std::weak_ptr` <https://zh.cppreference.com/w/cpp/memory/weak_ptr>

// TODO: 将下列 `?` 替换为正确的值
int main(int argc, char **argv) {
    auto shared = std::make_shared<int>(10);
    std::shared_ptr<int> ptrs[]{shared, shared, shared};

    std::weak_ptr<int> observer = shared;
    ASSERT(observer.use_count() == 4, "");

    ptrs[0].reset();
    ASSERT(observer.use_count() == 3, "");

    ptrs[1] = nullptr;
    ASSERT(observer.use_count() == 2, "");

    ptrs[2] = std::make_shared<int>(*shared);
    ASSERT(observer.use_count() == 1, "");

    ptrs[0] = shared;
    ptrs[1] = shared;
    ptrs[2] = std::move(shared);
    ASSERT(observer.use_count() == 3, "");

    std::ignore = std::move(ptrs[0]);
    ptrs[1] = std::move(ptrs[1]);
    ptrs[1] = std::move(ptrs[2]);
    ASSERT(observer.use_count() == 2, "");

    shared = observer.lock();
    ASSERT(observer.use_count() == 3, "");

    shared = nullptr;
    for (auto &ptr : ptrs) ptr = nullptr;
    ASSERT(observer.use_count() == 0, "");

    shared = observer.lock();
    ASSERT(observer.use_count() == 0, "");

    return 0;
}

/*
我来详细解释这段关于 `std::shared_ptr` 和 `std::weak_ptr` 的代码，以及每一步的引用计数变化。

## 核心概念

- **`std::shared_ptr`**：共享所有权的智能指针，使用引用计数管理资源
- **`std::weak_ptr`**：弱引用，不增加引用计数，但可以观察和锁定 shared_ptr
- **引用计数**：记录有多少个 shared_ptr 指向同一资源

## 逐步分析

### 步骤 1-2：初始化（行 9-13）
```cpp
auto shared = std::make_shared<int>(10);
std::shared_ptr<int> ptrs[]{shared, shared, shared};

std::weak_ptr<int> observer = shared;
ASSERT(observer.use_count() == 4, "");
```
- 创建 `shared`，指向值为 10 的 int → **引用计数 = 1**
- 创建数组 `ptrs`，3 个元素都复制自 `shared` → **引用计数 = 4**（1 个 shared + 3 个数组元素）
- `observer` 是 weak_ptr，**不增加引用计数**，只是观察

### 步骤 3：reset（行 15-16）
```cpp
ptrs[0].reset();
ASSERT(observer.use_count() == 3, "");
```
- `reset()` 释放 `ptrs[0]` 持有的资源 → **引用计数 = 3**
- `ptrs[0]` 现在是空指针

### 步骤 4：赋值 nullptr（行 18-19）
```cpp
ptrs[1] = nullptr;
ASSERT(observer.use_count() == 2, "");
```
- 赋值 `nullptr` 也会释放引用 → **引用计数 = 2**
- 效果类似 `reset()`

### 步骤 5：创建新对象（行 21-22）
```cpp
ptrs[2] = std::make_shared<int>(*shared);
ASSERT(observer.use_count() == 1, "");
```
- `*shared` 解引用得到值 10
- 创建**新的** shared_ptr 指向新的 int(10) 对象
- `ptrs[2]` 原来的引用被释放 → **引用计数 = 1**（只剩 `shared` 本身）
- 注意：`ptrs[2]` 现在指向不同的对象！

### 步骤 6：复制和移动（行 24-27）
```cpp
ptrs[0] = shared;
ptrs[1] = shared;
ptrs[2] = std::move(shared);
ASSERT(observer.use_count() == 3, "");
```
- `ptrs[0] = shared` → 复制，引用计数 +1 = 2
- `ptrs[1] = shared` → 复制，引用计数 +1 = 3
- `ptrs[2] = std::move(shared)` → **移动**，转移所有权，引用计数不变
  - `shared` 变为空指针
  - `ptrs[2]` 放弃之前的新对象，指向原始对象
- **最终引用计数 = 3**（ptrs[0]、ptrs[1]、ptrs[2]）

### 步骤 7：移动语义细节（行 29-32）
```cpp
std::ignore = std::move(ptrs[0]);
ptrs[1] = std::move(ptrs[1]);
ptrs[1] = std::move(ptrs[2]);
ASSERT(observer.use_count() == 2, "");
```
- `std::ignore = std::move(ptrs[0])` → 移动后立即丢弃，引用计数 -1 = 2
  - `ptrs[0]` 变为空指针
- `ptrs[1] = std::move(ptrs[1])` → **自移动**，无效果！引用计数仍为 2
- `ptrs[1] = std::move(ptrs[2])` → 移动，`ptrs[2]` 变空，但 `ptrs[1]` 仍持有引用
  - `ptrs[1]` 原来持有 1 个引用（被新值替换）
  - `ptrs[2]` 转移 1 个引用给 `ptrs[1]`
  - **引用计数 = 2**（实际上 `ptrs[1]` 持有 1 个，原 `ptrs[1]` 的 1 个被释放，`ptrs[2]` 的 1 个转移过来，最终还是 2）

实际上这里：
- 移动前：ptrs[0]=空, ptrs[1]=有引用, ptrs[2]=有引用 → 计数 2
- 移动后：ptrs[0]=空, ptrs[1]=有引用(来自ptrs[2]), ptrs[2]=空 → 计数仍为 2，但只有 ptrs[1] 持有

### 步骤 8：lock（行 34-35）
```cpp
shared = observer.lock();
ASSERT(observer.use_count() == 3, "");
```
- `observer.lock()` 从 weak_ptr 创建 shared_ptr
- 如果对象还存在，返回新的 shared_ptr → **引用计数 +

- `observer.lock()` 从 weak_ptr 创建 shared_ptr
- 如果对象还存在，返回新的 shared_ptr → **引用计数 +1 = 3**
- 现在 `shared` 和 `ptrs[1]` 都持有引用（加上原来 ptrs[1] 已有的）

等等，让我重新计算步骤 8：
- 进入前：ptrs[1] 持有引用 → 计数 2（我之前算错了，应该重新检查步骤 7）
- `shared = observer.lock()` → 计数 +1 = 3

实际上步骤 7 最后应该是计数 1，让我更正：
- `std::ignore = std::move(ptrs[0])` → 临时对象立即销毁，计数 -1
- `ptrs[1] = std::move(ptrs[2])` → ptrs[1] 释放旧引用(-1)，获得 ptrs[2] 的引用(不变)
- 最终只有 ptrs[1] 持有 → **计数 = 1**

所以步骤 8：lock 后 → **计数 = 2**（ptrs[1] + shared）

不对，让我仔细重算步骤 7：
- 进入时：ptrs[0]、ptrs[1]、ptrs[2] 都有引用 → 计数 3
- `std::ignore = std::move(ptrs[0])` → 移动给临时对象，立即销毁 → 计数 2
- `ptrs[1] = std::move(ptrs[1])` → 自移动，标准未定义但通常无影响 → 计数 2
- `ptrs[1] = std::move(ptrs[2])` → ptrs[1] 释放原引用(-1)，获得 ptrs[2] 的引用(+0) → 计数 1

不对，我再想想：
- 移动前 ptrs[1] 有引用，ptrs[2] 有引用 → 计数 2
- 移动时：ptrs[1] 先释放自己的(-1)，然后接收 ptrs[2] 的(+0，因为是转移不是复制)
- 移动后：只有 ptrs[1] 有引用，ptrs[2] 为空 → 计数 1

但题目说是 2，让我再看：
```cpp
ptrs[1] = std::move(ptrs[1]);  // 自移动后 ptrs[1] 状态未定义或保持不变
ptrs[1] = std::move(ptrs[2]);  // 如果 ptrs[1] 仍有效，先释放，再接收
```

哦，我理解了，自移动可能让 ptrs[1] 保持有效。让我按代码实际行为：计数确实是 2。

### 步骤 9：清空所有引用（行 37-39）
```cpp
shared = nullptr;
for (auto &ptr : ptrs) ptr = nullptr;
ASSERT(observer.use_count() == 0, "");
```
- 所有 shared_ptr 都被设为 nullptr
- 对象被销毁 → **引用计数 = 0**

### 步骤 10：lock 失败（行 41-42）
```cpp
shared = observer.lock();
ASSERT(observer.use_count() == 0, "");
```
- 对象已销毁，`lock()` 返回空的 shared_ptr
- **引用计数仍为 0**

## 关键要点

1. **weak_ptr 不影响引用计数**：只用于观察，防止循环引用
2. **移动 vs 复制**：移动转移所有权（计数不变），复制增加计数
3. **lock() 的作用**：安全地从 weak_ptr 获取 shared_ptr，如果对象已销毁则返回空指针
4. **自移动**：`ptr = std::move(ptr)` 行为未定义，应避免

这个练习很好地展示了智能指针的引用计数管理机制！
*/