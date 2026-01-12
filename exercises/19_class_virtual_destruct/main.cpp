#include "../exercise.h"

// READ: 静态字段 <https://zh.cppreference.com/w/cpp/language/static>
// READ: 虚析构函数 <https://zh.cppreference.com/w/cpp/language/destructor>

struct A {
    // TODO: 正确初始化静态字段
    static int num_a;

    A() {
        ++num_a;
    }
    virtual ~A() {
        --num_a;
    }

    virtual char name() const {
        return 'A';
    }
};
int A::num_a = 0;
struct B final : public A {
    // TODO: 正确初始化静态字段
    static int num_b;

    B() {
        ++num_b;
    }
    virtual ~B(){
        --num_b;
    }

    char name() const final {
        return 'B';
    }
};
int B::num_b = 0;
int main(int argc, char **argv) {
    auto a = new A;
    auto b = new B;
    ASSERT(A::num_a == 2, "Fill in the correct value for A::num_a");
    ASSERT(B::num_b == 1, "Fill in the correct value for B::num_b");
    ASSERT(a->name() == 'A', "Fill in the correct value for a->name()");
    ASSERT(b->name() == 'B', "Fill in the correct value for b->name()");

    delete a;
    delete b;
    ASSERT(A::num_a == 0, "Every A was destroyed");
    ASSERT(B::num_b == 0, "Every B was destroyed");

    A *ab = new B;// 派生类指针可以随意转换为基类指针
    ASSERT(A::num_a == 1, "Fill in the correct value for A::num_a");
    ASSERT(B::num_b == 1, "Fill in the correct value for B::num_b");
    ASSERT(ab->name() == 'B', "Fill in the correct value for ab->name()");

    // TODO: 基类指针无法随意转换为派生类指针，补全正确的转换语句
    // B &bb = *ab;
    // B &bb = static_cast<B&>(*ab);
    // B &bb = dynamic_cast<B &>(*ab);
    // ASSERT(bb.name() == 'B', "Fill in the correct value for bb->name()");
    B *bb = dynamic_cast<B *>(ab);
    ASSERT(bb->name() == 'B', "Fill in the correct value for bb->name()");
    // TODO: ---- 以下代码不要修改，通过改正类定义解决编译问题 ----
    delete ab;// 通过指针可以删除指向的对象，即使是多态对象
    ASSERT(A::num_a == 0, "Every A was destroyed");
    ASSERT(B::num_b == 0, "Every B was destroyed");

    return 0;
}

/*
我来详细解释这份关于虚析构函数的代码，这是 C++ 中非常重要的概念。

## 代码结构分析

### 1. 继承层次结构
```
A (基类)
└── B (派生类，final)
```

### 2. 核心概念
- **静态成员变量**：用于对象计数
- **虚析构函数**：确保多态销毁
- **类型转换**：基类指针与派生类指针的转换

## 类定义详解

### 1. 基类 A
```cpp
struct A {
    static int num_a;  // 静态成员变量：统计 A 对象数量

    A() {
        ++num_a;  // 构造函数：创建对象时计数 +1
    }
    virtual ~A() {  // 虚析构函数：销毁对象时计数 -1
        --num_a;
    }

    virtual char name() const {  // 虚函数：支持多态
        return 'A';
    }
};

int A::num_a = 0;  // 静态成员变量定义
```

**关键点**：
- `virtual ~A()`：虚析构函数，确保派生类析构函数被正确调用
- `static int num_a`：类级别的计数器，所有 A 对象共享

### 2. 派生类 B
```cpp
struct B final : public A {  // final：禁止进一步继承
    static int num_b;  // 静态成员变量：统计 B 对象数量

    B() {
        ++num_b;  // 构造函数：创建 B 对象时计数 +1
    }
    virtual ~B() {  // 虚析构函数：销毁 B 对象时计数 -1
        --num_b;
    }

    char name() const final {  // 重写虚函数，final 禁止进一步重写
        return 'B';
    }
};

int B::num_b = 0;  // 静态成员变量定义
```

**关键点**：
- `final`：禁止进一步继承
- `virtual ~B()`：虚析构函数，确保正确销毁
- 继承自 A，所以创建 B 对象时，A 的构造函数也会被调用

## 主函数执行流程

### 1. 第一阶段：直接创建对象
```cpp
auto a = new A;  // 创建 A 对象
auto b = new B;  // 创建 B 对象
```

**执行过程**：
```cpp
// 创建 A 对象
A::A() -> A::num_a = 1

// 创建 B 对象
A::A() -> A::num_a = 2  (B 继承自 A)
B::B() -> B::num_b = 1
```

**断言检查**：
```cpp
ASSERT(A::num_a == 2, "Fill in the correct value for A::num_a");  // 2个A对象
ASSERT(B::num_b == 1, "Fill in the correct value for B::num_b");  // 1个B对象
```

### 2. 第二阶段：直接删除对象
```cpp
delete a;  // 删除 A 对象
delete b;  // 删除 B 对象
```

**执行过程**：
```cpp
// 删除 A 对象
A::~A() -> A::num_a = 1

// 删除 B 对象
B::~B() -> B::num_b = 0  (先调用派生类析构函数)
A::~A() -> A::num_a = 0  (再调用基类析构函数)
```

**断言检查**：
```cpp
ASSERT(A::num_a == 0, "Every A was destroyed");  // 所有A对象已销毁
ASSERT(B::num_b == 0, "Every B was destroyed");  // 所有B对象已销毁
```

### 3. 第三阶段：多态创建和删除
```cpp
A *ab = new B;  // 通过基类指针创建派生类对象
```

**执行过程**：
```cpp
A::A() -> A::num_a = 1  (基类构造函数)
B::B() -> B::num_b = 1  (派生类构造函数)
```

**断言检查**：
```cpp
ASSERT(A::num_a == 1, "Fill in the correct value for A::num_a");  // 1个A对象
ASSERT(B::num_b == 1, "Fill in the correct value for B::num_b");  // 1个B对象
ASSERT(ab->name() == 'B', "Fill in the correct value for ab->name()");  // 多态调用
```

### 4. 第四阶段：类型转换
```cpp
B *bb = dynamic_cast<B *>(ab);  // 向下转换
ASSERT(bb->name() == 'B', "Fill in the correct value for bb->name()");
```

**关键点**：
- `dynamic_cast`：运行时类型检查，安全转换
- 如果转换失败，返回 `nullptr`
- 这里转换成功，因为 `ab` 实际指向 B 对象

### 5. 第五阶段：多态删除
```cpp
delete ab;  // 通过基类指针删除派生类对象
```

**执行过程**：
```cpp
B::~B() -> B::num_b = 0  (先调用派生类析构函数)
A::~A() -> A::num_a = 0  (再调用基类析构函数)
```

**断言检查**：
```cpp
ASSERT(A::num_a == 0, "Every A was destroyed");  // 所有A对象已销毁
ASSERT(B::num_b == 0, "Every B was destroyed");  // 所有B对象已销毁
```

## 关键概念详解

### 1. 虚析构函数的重要性

**没有虚析构函数时**：
```cpp
A *ab = new B;
delete ab;  // 只调用 A::~A()，不调用 B::~B()
// 结果：B::num_b 不会减少，导致内存泄漏和计数错误
```

**有虚析构函数时**：
```cpp
A *ab = new B;
delete ab;  // 先调用 B::~B()，再调用 A::~A()
// 结果：正确调用所有析构函数
```

### 2. 多态性体现

```cpp
A *ab = new B;
ab->name();  // 调用 B::name()，不是 A::name()
```

**原因**：`name()` 是虚函数，根据实际对象类型决定调用哪个版本。

### 3. 类型转换

```cpp
A *ab = new B;
B *bb = dynamic_cast<B *>(ab);  // 安全的向下转换
```

**`dynamic_cast` vs `static_cast`**：
- `dynamic_cast`：运行时检查，失败返回 `nullptr`
- `static_cast`：编译时检查，不安全但高效

### 4. 静态成员变量

```cpp
static int num_a;  // 声明
int A::num_a = 0;  // 定义
```

**特点**：
- 所有对象共享同一个变量
- 需要在类外定义
- 用于类级别的计数

## 执行时序图

```
创建阶段：
A::A() -> A::num_a = 1
B::B() -> A::num_a = 2, B::num_b = 1

删除阶段：
A::~A() -> A::num_a = 1
B::~B() -> B::num_b = 0
A::~A() -> A::num_a = 0

多态阶段：
A::A() -> A::num_a = 1
B::B() -> B::num_b = 1
B::~B() -> B::num_b = 0
A::~A() -> A::num_a = 0
```

## 总结

这个例子展示了：

1. **虚析构函数的重要性**：确保多态对象的正确销毁
2. **静态成员变量的使用**：实现对象计数
3. **多态性的实现**：通过虚函数实现运行时多态
4. **类型转换的安全性**：使用 `dynamic_cast` 进行安全转换
5. **继承层次中的构造和析构顺序**：先构造基类，再构造派生类；先析构派生类，再析构基类

这些概念是 C++ 面向对象编程的核心，理解它们对编写正确的 C++ 代码非常重要。
*/

/*
error: 19_class_virtual_destruct/main.cpp:8:16: error: non-const static data member must be initialized out of line
    8 |     static int num_a = 0;
      |                ^       ~
      在 C++ 中，非 const 静态成员变量不能在类内初始化（C++11 之前），必须在类外定义。
static int num_a;

error: 19_class_virtual_destruct/main.cpp:56:8: error: non-const lvalue reference to type 'B' cannot bind to a value of unrelated type 'A'
   56 |     B &bb = *ab;
      |        ^    ~~~
A *ab = new B;  // ab 是 A* 类型，指向 B 对象
B &bb = *ab;    // 错误：不能直接将 A* 解引用后绑定到 B&

虽然 ab 实际指向的是 B 对象，但编译器只知道它是 A* 类型，不能直接转换为 B&。
1. 使用 static_cast 进行向下转换


我来分析为什么断言失败。从错误信息可以看出：

```
Assertion failed at line #66: 
B::num_b == 0
Message: Every B was destroyed
```

## 问题分析

### 1. 断言失败的原因
程序期望 `B::num_b == 0`，但实际值不是 0，说明 B 对象没有被正确销毁。

### 2. 根本原因：缺少虚析构函数

看代码中的警告：
```
warning: delete called on non-final 'A' that has virtual functions but non-virtual destructor
```

**问题**：类 A 有虚函数但没有虚析构函数！

```cpp
struct A {
    virtual char name() const {  // 有虚函数
        return 'A';
    }
    ~A() {  // 但不是虚析构函数！
        --num_a;
    }
};
```

## 问题详解

### 1. 当通过基类指针删除派生类对象时

```cpp
A *ab = new B;  // ab 指向 B 对象
delete ab;      // 通过 A* 指针删除 B 对象
```

**没有虚析构函数时**：
- 只调用 `A::~A()`（基类析构函数）
- **不调用** `B::~B()`（派生类析构函数）
- 结果：`B::num_b` 没有减少，仍然是 1

**有虚析构函数时**：
- 先调用 `B::~B()`（派生类析构函数）
- 再调用 `A::~A()`（基类析构函数）
- 结果：`B::num_b` 正确减少到 0

## 解决方案

### 1. 添加虚析构函数

```cpp
struct A {
    static int num_a;

    A() {
        ++num_a;
    }
    virtual ~A() {  // 添加 virtual 关键字
        --num_a;
    }

    virtual char name() const {
        return 'A';
    }
};
```

### 2. 完整的修正代码

```cpp
#include "../exercise.h"

struct A {
    static int num_a;

    A() {
        ++num_a;
    }
    virtual ~A() {  // 关键修改：添加 virtual
        --num_a;
    }

    virtual char name() const {
        return 'A';
    }
};

int A::num_a = 0;

struct B final : public A {
    static int num_b;

    B() {
        ++num_b;
    }
    ~B() {
        --num_b;
    }

    char name() const final {
        return 'B';
    }
};

int B::num_b = 0;

int main(int argc, char **argv) {
    auto a = new A;
    auto b = new B;
    ASSERT(A::num_a == 2, "Fill in the correct value for A::num_a");
    ASSERT(B::num_b == 1, "Fill in the correct value for B::num_b");
    ASSERT(a->name() == 'A', "Fill in the correct value for a->name()");
    ASSERT(b->name() == 'B', "Fill in the correct value for b->name()");

    delete a;
    delete b;
    ASSERT(A::num_a == 0, "Every A was destroyed");
    ASSERT(B::num_b == 0, "Every B was destroyed");

    A *ab = new B;
    ASSERT(A::num_a == 1, "Fill in the correct value for A::num_a");
    ASSERT(B::num_b == 1, "Fill in the correct value for B::num_b");
    ASSERT(ab->name() == 'B', "Fill in the correct value for ab->name()");

    B *bb = dynamic_cast<B *>(ab);
    ASSERT(bb->name() == 'B', "Fill in the correct value for bb->name()");

    delete ab;  // 现在会正确调用 B::~B()
    ASSERT(A::num_a == 0, "Every A was destroyed");
    ASSERT(B::num_b == 0, "Every B was destroyed");  // 现在会通过

    return 0;
}
```

## 执行流程对比

### 修改前（没有虚析构函数）
```cpp
A *ab = new B;  // A::num_a = 1, B::num_b = 1
delete ab;      // 只调用 A::~A()
                // A::num_a = 0, B::num_b = 1 (没有减少！)
```

### 修改后（有虚析构函数）
```cpp
A *ab = new B;  // A::num_a = 1, B::num_b = 1
delete ab;      // 先调用 B::~B()，再调用 A::~A()
                // A::num_a = 0, B::num_b = 0 (正确！)
```

## 关键理解点

### 1. 虚析构函数的重要性
- 当类有虚函数时，通常也应该有虚析构函数
- 确保通过基类指针删除派生类对象时，能正确调用派生类的析构函数

### 2. 多态销毁
```cpp
Base* ptr = new Derived();
delete ptr;  // 需要虚析构函数才能正确销毁
```

### 3. 编译器警告的意义
```
warning: delete called on non-final 'A' that has virtual functions but non-virtual destructor
```
这个警告就是在提醒你：有虚函数但没有虚析构函数，可能导致派生类析构函数不被调用。

## 总结

断言失败的根本原因是：
1. **缺少虚析构函数**
2. **通过基类指针删除派生类对象时，派生类析构函数没有被调用**
3. **导致 `B::num_b` 计数不正确**

添加 `virtual` 关键字到析构函数就能解决这个问题。

*/