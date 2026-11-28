// =====================================================================================
// LValue / RValue
// =====================================================================================

module modern_cpp:rvalue_lvalue;

import std;

namespace {

    // lvalue reference
    void sayHello(std::string& message) {
        std::println("sayHello [std::string&]:  {}", message);
    }

    // rvalue reference
    void sayHello(std::string&& message) {
        std::println("sayHello [std::string&&]: {}", message);
    }

    void rvalue_lvalue_01() {

        std::string a = "Hello";
        std::string b = " World";

        sayHello(a);
        sayHello(a + b);
    }

    // -------------------------------------------------------------------

    void helper(std::string&& message)
    {
        sayHello(message);
        // sayHello(std::move(message));    // casting an lvalue to an rvalue
    }

    void rvalue_lvalue_02()
    {
        helper(std::string("Where are we going ..."));
    }

    // -------------------------------------------------------------------

    void rvalue_lvalue_03() {

        std::string s = "Hello";

        sayHello(s);
        // versus
        sayHello(std::move(s));  // casts an lvalue to an rvalue
    }

    // -------------------------------------------------------------------

    void rvalue_lvalue_04() {

        int a = 2;
        int b = 3;

        int& ri = a;          // Ok: lvalue reference binds to an lvalue

        // int& i = 123;      // error: non-const lvalue reference cannot bind to an rvalue

        int&& i = 123;        // Ok: binds to a temporary initialized from the literal

        const int& j = 123;   // Ok: const lvalue reference binds to lvalues and rvalues

        // int& k = a + b;    // error: a + b is an rvalue (prvalue)

        int&& k = a + b;      // Ok: rvalue reference binds to an rvalue
    }
}

void main_rvalue_lvalue()
{
    rvalue_lvalue_01();
    rvalue_lvalue_02();
    rvalue_lvalue_03();
    rvalue_lvalue_04();
}

// =====================================================================================
// End-of-File
// =====================================================================================
