// =====================================================================================
// VirtualBaseClassDestructor.cpp // Virtual Destructor in a Base Class
// =====================================================================================

module modern_cpp:virtual_base_class_destructor;

import std;

namespace {

    class Base
    {
    public:
        // Problem: this destructor is not virtual
        // Fix: virtual ~Base()

        ~Base()  // <== add keyword 'virtual' in front of this line !!!
        {
            // do some important cleanup in class Base
            std::println("d'tor Base");
        }

        // some virtual methods
        virtual void doSomething() { std::println("Base::doSomething"); }
    };

    class Derived : public Base
    {
    public:
        // After fixing Base:
        // <== add keyword 'override' at the end of this line !!!

        ~Derived() // override
        {
            // do some important cleanup in class Derived
            std::println("d'tor Derived");
        }

        void doSomething() override { std::println("Derived::doSomething"); }
    };
}

void main_virtual_base_class_destructor()
{
    Base* b = new Derived();
    // use b
    b->doSomething();

    delete b; // here's the problem: Undefined Behaviour: ~Base() is not virtual
}

// =====================================================================================
// End-of-File
// =====================================================================================
