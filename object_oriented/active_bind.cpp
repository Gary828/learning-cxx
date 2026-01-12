#include <iostream>

// 函数指针
using namespace std;
class Base {

public:
    virtual void func() { cout << "Base::func" << endl; }
};

class Derived : public Base {
public:
    void func() override { cout << "Derived::func" << endl; }
};

int main() {
    Derived d;
    d.func(); //static bind
    Derived* ptr = &d;
    ptr->func();
    Base* ptr2 = &d;
    ptr2->func();
    return 0;
}
