#include "../exercise.h"

// READ: <https://stackoverflow.com/questions/156767/whats-the-difference-between-an-argument-and-a-parameter>
// THINK: 参数都有哪些传递方式？如何选择传递方式？ 值传递、引用传递、指针传递，默认是值传递，指针传递和引用传递都是地址传递，但是引用传递是别名，而指针传递是地址传递。

void func_value(int);
void func_reference(int&);
void func_pointer(int*);

// TODO: 为下列 ASSERT 填写正确的值
int main(int argc, char **argv) {
    auto arg = 99;
    ASSERT(arg == 99, "arg should be ?");
    std::cout << "befor func_value call: " << arg << std::endl;
    func_value(arg);
    ASSERT(arg == 99, "arg should be ?");
    std::cout << "after func_value call: " << arg << std::endl;

    // 测试引用传递
    std::cout << "\n--- Testing Reference Pass ---" << std::endl;
    auto arg_ref = 99;
    ASSERT(arg_ref == 99, "arg_ref should be 99");
    std::cout << "before func_reference call: " << arg_ref << std::endl;
    func_reference(arg_ref);
    ASSERT(arg_ref == 100, "arg_ref should be 100");  // 引用传递会改变原值
    std::cout << "after func_reference call: " << arg_ref << std::endl;
    
    // 测试指针传递
    std::cout << "\n--- Testing Pointer Pass ---" << std::endl;
    auto arg_ptr = 99;
    ASSERT(arg_ptr == 99, "arg_ptr should be 99");
    std::cout << "before func_pointer call: " << arg_ptr << std::endl;
    func_pointer(&arg_ptr);
    ASSERT(arg_ptr == 100, "arg_ptr should be 100");  // 指针传递会改变原值
    std::cout << "after func_pointer call: " << arg_ptr << std::endl;
    

    return 0;
}

// TODO: 为下列 ASSERT 填写正确的值
void func_value(int param) {
    ASSERT(param == 99, "param should be ?");
    std::cout << "befor add: " << param << std::endl;
    param += 1;
    ASSERT(param == 100, "param should be ?");
    std::cout << "after add: " << param << std::endl;
}

void func_reference(int& param) {
    ASSERT(param == 99, "param should be ?");
    std::cout << "befor add: " << param << std::endl;
    param += 1;
    ASSERT(param == 100, "param should be ?");
    std::cout << "after add: " << param << std::endl;
}
void func_pointer(int* param) {
    ASSERT(*param == 99, "param should be ?");
    std::cout << "befor add: " << *param << std::endl;
    *param += 1;
    ASSERT(*param == 100, "param should be ?");
    std::cout << "after add: " << *param << std::endl;
}


/*
值传递：传递的是值的副本，函数内部修改不会影响原变量
引用传递：传递的是变量的别名，函数内部修改会直接影响原变量
指针传递：传递的是变量的地址，通过解引用操作符 * 可以修改原变量
*/