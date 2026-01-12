#include "../exercise.h"

constexpr unsigned long long fibonacci(int i) {
    switch (i) {
        case 0:
            return 0;
        case 1:
            return 1;
        default:
            return fibonacci(i - 1) + fibonacci(i - 2);
    }
}

int main(int argc, char **argv) {
    constexpr auto FIB20 = fibonacci(20);
    ASSERT(FIB20 == 6765, "fibonacci(20) should be 6765");
    std::cout << "fibonacci(20) = " << FIB20 << std::endl;

    // TODO: 观察错误信息，修改一处，使代码编译运行
    // PS: 编译运行，但是不一定能算出结果……
    constexpr auto ANS_N = 29; // 90会卡住
    auto ANS = fibonacci(ANS_N);
    std::cout << "fibonacci(" << ANS_N << ") = " << ANS << std::endl;

    return 0;
}

/*
关键理解点
constexpr 的限制：
必须在编译时就能计算出结果
递归深度有限制（通常几百到几千步）
不能有无限循环或过深的递归
fibonacci(20) vs fibonacci(90)：
fibonacci(20) 递归深度相对较小，编译器可以在编译时计算
fibonacci(90) 递归深度太大，超过了编译器的编译时计算限制
性能考虑：
即使去掉 constexpr，fibonacci(90) 的递归实现效率仍然很低
实际项目中应该使用迭代或记忆化递归来优化
为什么这样修改能解决问题
去掉 constexpr 后，ANS 变量在运行时计算，不再受编译时计算限制
fibonacci 函数本身仍然是 constexpr，所以 fibonacci(20) 仍然可以在编译时计算
这样既保持了代码的功能，又避免了编译错误
这个例子很好地展示了 constexpr 的适用场景和限制
*/
