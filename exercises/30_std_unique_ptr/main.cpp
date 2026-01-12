#include "../exercise.h"
#include <cstring>
#include <memory>
#include <string>
#include <vector>

// READ: `std::unique_ptr` <https://zh.cppreference.com/w/cpp/memory/unique_ptr>

std::vector<std::string> RECORDS;

class Resource {
    std::string _records;

public:
    void record(char record) {
        _records.push_back(record);
    }

    ~Resource() {
        RECORDS.push_back(_records);
    }
};

using Unique = std::unique_ptr<Resource>;
Unique reset(Unique ptr) {
    if (ptr) ptr->record('r');
    return std::make_unique<Resource>();
}
Unique drop(Unique ptr) {
    if (ptr) ptr->record('d');
    return nullptr;
}
Unique forward(Unique ptr) {
    if (ptr) ptr->record('f');
    return ptr;
}

int main(int argc, char **argv) {
    std::vector<std::string> problems[3];

    drop(forward(reset(nullptr)));
    problems[0] = std::move(RECORDS);

    forward(drop(reset(forward(forward(reset(nullptr))))));
    problems[1] = std::move(RECORDS);

    drop(drop(reset(drop(reset(reset(nullptr))))));
    problems[2] = std::move(RECORDS);

    // ---- 不要修改以上代码 ----

    std::vector<const char *> answers[]{
        {"fd"},
        // TODO: 分析 problems[1] 中资源的生命周期，将记录填入 `std::vector`
        // NOTICE: 此题结果依赖对象析构逻辑，平台相关，提交时以 CI 实际运行平台为准
        {"d", "ffr"},
        {"d", "d", "r"},
    };

    // ---- 不要修改以下代码 ----

    for (auto i = 0; i < 3; ++i) {
        std::cout<<problems[i].size()<<std::endl;
        ASSERT(problems[i].size() == answers[i].size(), "wrong size");
        for (auto j = 0; j < problems[i].size(); ++j) {
            std::cout<<problems[i][j]<<std::endl;
            ASSERT(std::strcmp(problems[i][j].c_str(), answers[i][j]) == 0, "wrong location");
        }
    }

    return 0;
}
/*
我来详细解释一下这段代码的执行流程和为什么会产生这样的输出。

关键点在于理解 `std::unique_ptr` 的生命周期和 `Resource` 对象何时被析构。

## 核心机制

1. **记录机制**：每次调用 `record()` 时，会在当前 Resource 对象的 `_records` 中追加字符
2. **析构机制**：当 `unique_ptr` 被销毁时，会调用 Resource 的析构函数，将 `_records` 字符串存入全局 `RECORDS` 向量

## 逐个分析

### Problem 0: `drop(forward(reset(nullptr)))`

执行顺序（从内向外）：
1. `reset(nullptr)` → 创建新资源 R1
2. `forward(R1)` → R1 记录 `'f'`，返回 R1
3. `drop(R1)` → R1 记录 `'d'`，返回 nullptr
4. 表达式结束，R1 被销毁 → 析构函数将 `"fd"` 存入 RECORDS

**输出**: `["fd"]` → 1 个字符串

### Problem 1: `forward(drop(reset(forward(forward(reset(nullptr))))))`

执行顺序：
1. `reset(nullptr)` → 创建 R1
2. `forward(R1)` → R1 记录 `'f'`，返回 R1
3. `forward(R1)` → R1 记录 `'f'`，返回 R1
4. `reset(R1)` → R1 记录 `'r'`，创建新资源 R2，**R1 在此时被替换（但尚未析构）**
5. `drop(R2)` → R2 记录 `'d'`，返回 nullptr，**R2 被销毁** → `"d"` 存入 RECORDS
6. `forward(nullptr)` → 返回 nullptr
7. 表达式结束，**R1 被销毁** → `"ffr"` 存入 RECORDS

**输出**: `["d", "ffr"]` → 2 个字符串

这里的关键是**析构顺序**：R2 作为更外层的返回值先被销毁，R1 作为内层参数后被销毁。

### Problem 2: `drop(drop(reset(drop(reset(reset(nullptr))))))`

执行顺序：
1. `reset(nullptr)` → 创建 R1
2. `reset(R1)` → R1 记录 `'r'`，创建 R2，R1 被替换
3. `drop(R2)` → R2 记录 `'d'`，返回 nullptr，R2 被销毁 → `"d"` 存入
4. `reset(nullptr)` → 创建 R3
5. `drop(R3)` → R3 记录 `'d'`，返回 nullptr，R3 被销毁 → `"d"` 存入
6. `drop(nullptr)` → 返回 nullptr
7. 表达式结束，R1 被销毁 → `"r"` 存入

**输出**: `["d", "d", "r"]` → 3 个字符串

## 关键点

正如代码注释所说："**此题结果依赖对象析构逻辑，平台相关**"。

临时对象的析构顺序在 C++ 中有细微差别，特别是：
- 函数参数在函数调用后析构
- 函数返回的临时对象在完整表达式结束时析构
- 嵌套调用中，内层参数可能比外层返回值更晚析构

这就是为什么在 Problem 1 中，R2（记录 "d"）先被析构，R1（记录 "ffr"）后被析构；在 Problem 2 中，R1（记录 "r"）最后才被析构。
*/