#include "../exercise.h"

// READ: `static` 关键字 <https://zh.cppreference.com/w/cpp/language/storage_duration>
// THINK: 这个函数的两个 `static` 各自的作用是什么？

/*
这个 static 的作用是：
延长变量生命周期：static_ 变量在程序整个运行期间都存在
只初始化一次：= param 只在第一次调用函数时执行
保持状态：函数调用结束后，变量的值会被保留到下次调用
*/
static int func(int param) { 
    static int static_ = param;
    /*
    这个 static 的作用是：
    延长变量生命周期：static_ 变量在程序整个运行期间都存在
    只初始化一次：= param 只在第一次调用函数时执行
    保持状态：函数调用结束后，变量的值会被保留到下次调用
    */
    // std::cout << "static_ = " << static_ << std::endl;
    return static_++;
}

int main(int argc, char **argv) {
    // TODO: 将下列 `?` 替换为正确的数字
    // std::cout<<"func(5) = "<<func(5)<<std::endl;
    // std::cout<<"func(4) = "<<func(4)<<std::endl;
    // std::cout<<"func(3) = "<<func(3)<<std::endl;
    // std::cout<<"func(2) = "<<func(2)<<std::endl;
    // std::cout<<"func(1) = "<<func(1)<<std::endl;
    ASSERT(func(5) == 5, "static variable value incorrect");
    ASSERT(func(4) == 6, "static variable value incorrect");
    ASSERT(func(3) == 7, "static variable value incorrect");
    ASSERT(func(2) == 8, "static variable value incorrect");
    ASSERT(func(1) == 9, "static variable value incorrect");
    return 0;
}
