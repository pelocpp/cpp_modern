// =====================================================================================
// CopyMoveElision.cpp // Copy/Move Elision
// =====================================================================================

module modern_cpp:copy_move_elision;

import std;

namespace {

    class Foo
    {
    private:
        int m_value;

    public:
        Foo() : m_value{} {
            std::cout << "c'tor() [" << m_value << "]" << std::endl;
        }

        Foo(int value) : m_value{ value } {
            std::cout << "c'tor (int) [" << m_value << "]" << std::endl;
        }

        // "Rule-of-Five"
        ~Foo() {
            std::cout << "d'tor [" << m_value << "]" << std::endl;
        }

        Foo(const Foo& other) : m_value{ other.m_value } {
            std::cout << "copy-c'tor [" << m_value << "]" << std::endl;
        }

        Foo& operator=(const Foo& other) {
            if (this != &other) {     // otherwise self-copy would set the value to 0
                m_value = other.m_value;
                std::cout << "copy operator=" << std::endl;
            }
            return *this;
        }

        Foo(Foo&& other) noexcept : m_value{ other.m_value } {
            other.m_value = 0;        // make moved-from objects visible; purely for illustration
            std::cout << "move-c'tor [" << m_value << "]" << std::endl;
        }

        Foo& operator=(Foo&& other) noexcept {
            if (this != &other) {     // otherwise self-copy would set the value to 0
                m_value = other.m_value;
                other.m_value = 0;    // make moved-from objects visible; purely for illustration
                std::cout << "move operator=" << std::endl;
            }
            return *this;
        }
    };

    // test method
    Foo createData() {

        Foo data{ 1 };
        return data;                 // NRVO (Named Return Value Optimization): Is allowed, but not guaranteed.
                                     // Without elision, the move c'tor is called.

        // or
        // return Foo{ 1 };          // Since C++17: elision is mandatory

        // or
        // return std::move(data);   // Don't do this: it prevents NRVO
    }

    void copy_move_elision_01() {
        Foo data{ createData() };    // Since C++17: Copy Elistion. The result of createData() initializes 'data' directly
    }
}

void main_copy_move_elision()
{
    copy_move_elision_01();
}

// =====================================================================================
// End-of-File
// =====================================================================================