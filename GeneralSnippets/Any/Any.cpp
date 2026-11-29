// =====================================================================================
// Any.cpp // Klasse std::any
// =====================================================================================

module modern_cpp:any;

import std;

namespace {

    void any_01()
    {
        std::any a{ 1 };
        
        {
            const char* type{ a.type().name() };
            auto value{ std::any_cast<int>(a) };
            std::println("Value: {} / Type: {}", value, type);
        }

        a = 3.14;

        {
            const char* type{ a.type().name() };
            auto value{ std::any_cast<double>(a) };
            std::println("Value: {} / Type: {}", value, type);
        }

        a = true;

        {
            const char* type{ a.type().name() };
            auto value{ std::any_cast<bool>(a) };
            std::println("Value: {} / Type: {}", value, type);
        }

        // bad cast
        try
        {
            a = 1;
            auto value{ std::any_cast<float>(a) };  // any_cast needs the exact stored type
        }
        catch (const std::bad_any_cast & e)
        {
            std::println("{}", e.what());
        }

        // has value
        a = 1;

        if (a.has_value())
        {
            const char* type{ a.type().name() };
            auto value{ std::any_cast<int>(a) };
            std::println("Value: {} / Type: {}", value, type);
        }

        // reset
        a.reset();

        if (!a.has_value())
        {
            std::println("No value!");
        }

        // pointer to contained data
        a = 1;
        if (int* i{ std::any_cast<int>(&a) }) {     // pointer form of any_cast returns nullptr on a type mismatch
            std::println("{}", *i);
        }
    }

    void any_02()
    {
        std::any a1{ std::make_any<std::string>("Hello, std::any!") };
        std::any a2{ std::make_any<double>(123.456) };

        std::println("{}", std::any_cast<std::string&>(a1));
        std::println("{}", std::any_cast<double&>(a2));
    }

    using Row = std::tuple<std::any, std::any, std::any>;

    // helper method (forward declaration)
    std::string toString(const std::any&);

    void any_03()
    {
        Row row1{ 1, 2, 3  };
        Row row2{ '!',  std::string{"ABC"}, 99.99 };
        Row row3{ true, 123, false  };

        std::vector<Row> mySheet{ };

        mySheet.push_back(row1);
        mySheet.push_back(row2);
        mySheet.push_back(row3);

        for (const auto& [val1, val2, val3] : mySheet) {

            std::println("Value1: {}", toString(val1));
            std::println("Value2: {}", toString(val2));
            std::println("Value3: {}", toString(val3));
        }
    }

    std::string toString(const std::any& var)
    {
        if (var.type() == typeid (int)) {
            return std::to_string(std::any_cast<int>(var));
        }
        else if (var.type() == typeid (double)) {
            return std::to_string(std::any_cast<double>(var));
        }
        else if (var.type() == typeid (bool)) {
            return (std::any_cast<bool>(var)) ? "true" : "false";
        }
        else if (var.type() == typeid (char)) {
            char ch{ std::any_cast<char>(var) };
            return std::string{ ch };
        }
        else if (var.type() == typeid (std::string)) {
            return std::any_cast<std::string>(var);
        }
        else {
            return std::string("<Unknown>");
        }
    }

    void any_04() {

        // array with three instances of std::any (note: brace elision)
        const std::array<std::any, 3> many
        { 
            123,                    // int
            1.23,                   // double
            std::string{ "Hello" }  // std::string
        };

        // retrieve the container elements using random access 
        auto n       { std::any_cast<int>(many[0]) };
        auto f       { std::any_cast<double>(many[1]) };
        const auto& s{ std::any_cast<std::string>(many[2]) };   // prevent copy of string

        std::println("n: {}", n);
        std::println("f: {}", f);
        std::println("s: {}", s);

        // iterate container with an algorithm and execute a member function
        bool allHaveValues{ std::all_of (
            many.cbegin(),
            many.cend(),
            [] (const auto& a) -> bool {
                return a.has_value();
            }
        )};

        if (allHaveValues) {
            std::println("All std::any objects contain a value.");
        }
    }
}

void main_any()
{
    any_01();
    any_02();
    any_03();
    any_04();
}

// =====================================================================================
// End-of-File
// =====================================================================================
