// =====================================================================================
// MoveSemantics_Constructors.cpp // Move Semantics
// =====================================================================================

module modern_cpp:move_semantics;

import std;

namespace {

    class Contact
    {
    private:
        std::string m_name;
        std::size_t m_number;

    public:
        Contact() : m_name{}, m_number{} {}

        //Contact(const std::string& name, std::size_t number)
        //    : m_name{ name }, m_number{ number }
        //{}

        // versus

        Contact(std::string name, std::size_t number)
            : m_name{ std::move(name) }, m_number{ number }
        {}

        const auto& getName() const { return m_name; }
        auto getMobileNumber() const { return m_number; }
    };

    void move_semantics_constructors() {

        Contact hans{ "Hans", 12345 };

        std::string joseph{ "Sepp" };

        Contact sepp{ joseph, 12345 };
    }
}

void main_move_semantics_constructors()
{
    move_semantics_constructors();
}

// =====================================================================================
// End-of-File
// =====================================================================================
