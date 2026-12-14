// =====================================================================================
// Explicit.cpp // Keyword 'explicit'
// =====================================================================================

module modern_cpp:explicit_keyword;

import std;

namespace {

    class Complex {
    private:
        double m_real;
        double m_imag;

    public:
        // c'tors
        Complex() : Complex { 0.0, 0.0 } {}

        // experiment: remove the comment markers around 'explicit'
        /* explicit */ Complex(double real) : Complex{ real, 0.0 } {}

        Complex(double real, double imag) :
            m_real{ real }, m_imag{ imag } 
        {}

        // comparison operator
        bool operator == (const Complex& rhs) const
        {
            return (m_real == rhs.m_real and m_imag == rhs.m_imag);
        }
    };
}

void main_explicit_keyword()
{
    Complex c{ 3.0, 0.0 };

    if (c == 3.0)  // remove or add cast '(Complex)'
    {
        std::println("Equal objects");
    }
    else
    {
        std::println("Different objects");
    }

    // Without 'explicit': 3.0 is implicitly converted to Complex{ 3.0 }.
    // With 'explicit':    The line does not compile !!!
    //                     Write 'c == Complex{ 3.0 }' instead.
}

// =====================================================================================
// End-of-File
// =====================================================================================
