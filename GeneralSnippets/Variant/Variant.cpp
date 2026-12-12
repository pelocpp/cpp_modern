// =====================================================================================
// Variant.cpp // std::variant
// =====================================================================================

module;

#include <print>       // module implementation too unstable
#include <variant>     // module implementation too unstable

module modern_cpp:variant;

import std;

namespace {

    void variant_01() {

        std::variant<int, double, std::string> var{ 123 };

        // -------------------------------------------------

        {
            std::size_t index{ var.index() };
            int n{ std::get<int>(var) };  // std::get using type
            std::println("{} - Value: {}", index, n);
        }

        // -------------------------------------------------

        {
            std::size_t index{ var.index() };
            int n{ std::get<0>(var) };    // std::get using index
            std::println("{} - Value: {}", index, n);
        }

        // -------------------------------------------------
        {
            var = 123.456;                // we're now a double

            std::size_t index{ var.index() };
            double d{ std::get<double>(var) };
            std::println("{} - Value: {}", index, d);
        }

        // -------------------------------------------------
        {
            var = std::string{ "Hello" }; // we're now a std::string

            std::size_t index{ var.index() };
            std::string s{ std::get<std::string>(var) };
            std::println("{} - Value: {}", index, s);
        }

        // -------------------------------------------------

        {
            var.emplace<2>("Hello again");    // we're now a std::string again

            std::size_t index{ var.index() };
            std::string s{ std::get<std::string>(var) };
            std::println("{} - Value: {}", index, s);
        }

        // -------------------------------------------------

        {
            // std::get returns a reference, so you can change the value:

            std::get<std::string>(var) += " World";
            std::println("{} - Value: {}", var.index(), std::get<std::string>(var));
        }
    }

    // -------------------------------------------------------------------

    void variant_02() {

        std::variant<int, double, std::string> var;

        auto result{ std::holds_alternative<int>(var) };   // true, int is first alternative

        var = 123;
        result = std::holds_alternative<int>(var);         // true

        var = std::string{ "Hello" };
        result = std::holds_alternative<int>(var);         // false, the int was replaced
        
        var = 123.456;
        result = std::holds_alternative<double>(var);      // true, var is now double
    }
        
        
    // -------------------------------------------------------------------

    void variant_03() {

        // std::monostate is an empty placeholder type that makes a variant default-constructible
        using Value = std::variant<std::monostate, int, double, std::string>;

        Value value;

        if (std::holds_alternative<std::monostate>(value)) {
            std::println("No value present ...");
        }
    }

    // -------------------------------------------------------------------

    void variant_04() {

        // accessing a variant

        std::variant<int, double, std::string> var{ std::string{ "Hello" } };

        std::println("{} - Value: {}", var.index(), std::get<std::string>(var));

        // rely on exception being thrown
        try
        {
            double d = std::get<double>(var);
            std::println("double: {}", d);
        }
        catch (const std::bad_variant_access&)
        {
            std::println("Variant doesn't hold a double at this moment ...");
        }

        // same example without exception handling, by type
        if (double* pd = std::get_if<double>(&var)) {
            std::println("double: {}", *pd);
        }
        else {
            std::println("Variant doesn't hold a double at this moment ...");
        }

        // same example without exception handling, by index
        if (auto* pd = std::get_if<1>(&var)) {
            std::println("double: {}", *pd);
        }
        else {
            std::println("Variant doesn't hold a double at this moment ...");
        }

        var = 123;
        std::println("{} - Value: {}", var.index(), std::get<int>(var));
    }

    // -------------------------------------------------------------------

    void variant_05() {

        std::variant<int, double, std::string> var{ 123 };

        // using a generic visitor (matching all types in the variant)
        auto visitor = [](const auto& elem) {
            std::println("{}", elem);
        };

        std::visit(visitor, var);

        var = 123.456;
        std::visit(visitor, var);

        var = std::string{ "Hello" };
        std::visit(visitor, var);
    }

    // -------------------------------------------------------------------

    class Visitor
    {
    public:
        void operator() (int n) const {
            std::println("int: {}", n);
        }

        void operator() (double f) const {
            std::println("double: {}", f);
        }

        void operator() (const std::string& s) const {
            std::println("const std::string&: {}", s);
        }
    };

    void variant_06() {

        std::variant<int, double, std::string> var{ 123 };

        Visitor visitor;

        std::visit(visitor, var);

        var = 123.456;
        std::visit(visitor, var);

        var = std::string{ "Hello" };
        std::visit(visitor, var);
    }

    // -------------------------------------------------------------------

    void variant_07() {

        std::variant<int, double, std::string> var{ 123 };

        // using a generic visitor
        auto visitor = [](const auto& elem) {

            using ElemType = decltype (elem);
            using ElemTypeWithoutRef = typename std::remove_reference<ElemType>::type;
            using ElemTypeWithoutRefAndConst = typename std::remove_const_t<ElemTypeWithoutRef>;

            if constexpr (std::is_same<ElemTypeWithoutRefAndConst, int>::value)
            {
                std::println("=> int: {}", elem);
            }
            else if constexpr (std::is_same<ElemTypeWithoutRefAndConst, double>::value)
            {
                std::println("=> double: {}", elem);
            }
            else if constexpr (std::is_same<ElemTypeWithoutRefAndConst, std::string>::value)
            {
                std::println("=> std::string: {}", elem);
                std::size_t len = elem.length();
                std::println("=> length: {}", len);
            }
            else
            {
                std::println("=> Unknown: {}", elem);
            }
        };

        std::visit(visitor, var);

        var = 123.456;
        std::visit(visitor, var);

        var = std::string{ "Hello" };
        std::visit(visitor, var);
    }

    // -------------------------------------------------------------------

    void variant_08() {
    
        std::variant<int, double, std::string> var{ 123 };

        // using a generic visitor
        auto visitor = [](const auto& elem) {

            using BaseElemType = typename std::decay<decltype (elem)>::type;

            if constexpr (std::is_same<BaseElemType, int>::value)
            {
                std::println("=> int: {}", elem);
            }
            else if constexpr (std::is_same<BaseElemType, double>::value)
            {
                std::println("=> double: {}", elem);
            }
            else if constexpr (std::is_same<BaseElemType, std::string>::value)
            {
                std::println("=> std::string: {}", elem);
                auto len = elem.length();
                std::println("=> length: {}", len);
            }
            else
            {
                std::println("=> Unknown: {}", elem);
            }
        };

        std::visit(visitor, var);

        var = 123.456;
        std::visit(visitor, var);

        var = std::string{ "Hello" };
        std::visit(visitor, var);
    }

    // -------------------------------------------------------------------

    void variant_09() {

        std::vector<std::variant<int, long, long long, float, double>> vec
        {
            100, 200L, 300LL, 400.5F, 500.5 
        };

        // display each value
        std::print("Values: ");
        for (const auto& var : vec) {
            std::visit([](const auto& n) { std::print("{} ", n); }, var);
        }
        std::println();

        // display each type
        std::print("Types:  ");
        for (const auto& var : vec) {
            std::visit([](const auto& arg) { std::print("{} ", typeid(arg).name()); }, var);
        }
        std::println();

        // get the sum
        std::common_type<int, long, long long, float, double>::type res{};
        std::println("Type of Sum: {}", typeid(res).name());

        for (const auto& var : vec) {
            std::visit([&res](const auto& arg) { res += arg; }, var);
        }
        std::println("Sum:         {}", res);

        // double each value of the vector
        std::println("Values:      ");
        for (auto& var : vec) {
            std::visit([](auto& arg) { arg *= 2; }, var);
            std::visit([](const auto& arg) { std::print("{} ", arg); }, var);
        }
        std::println();
    }

    // -------------------------------------------------------------------

    void variant_10() {

        // inspecting a container according to what types are currently present

        using VariantType = std::variant<int, double, std::string>;

        auto vec = std::vector<VariantType>{ 123, 123.456, 456, 654.3221, 789 };

        auto numInts = std::count_if(
            vec.begin(),
            vec.end(),
            [](const auto& elem) {
                return std::holds_alternative<int>(elem);
            }
        );

        std::println("Found int's: {}", numInts);
    }

    // -------------------------------------------------------------------

    void variant_11() {

        // inspecting a container to find content by both type and value

        using VariantType = std::variant<int, double, std::string>;

        auto vec = std::vector<VariantType>{ 123, 123.456, 456, 654.3221, 789 };

        auto contains = std::any_of(
            vec.begin(),
            vec.end(),
            [](const auto& var) {
                return std::holds_alternative<int>(var) && std::get<int>(var) == 789;
            }
        );

        std::println("Found 789: {}", contains);
    }
    
    // -------------------------------------------------------------------

    template<class... Ts>
    struct overloaded : Ts... { using Ts::operator()...; };
    
    template<class... Ts> overloaded(Ts...) -> overloaded<Ts...>;

    void variant_12() {

        std::variant<int, double, std::string> var{ "Hello" };

        std::visit(overloaded{
            [](const int& i) { std::println("const int&: {}", i); },
            [](const double& f) { std::println("const double&: {}", f); },
            [](const std::string& s) { std::println("const std::string&: {}", s); }
            },
            var
        );

        var = 123;

        std::visit(overloaded{
            [](const int& i) { std::println("const int&: {}", i); },
            [](const double& f) { std::println("const double&: {}", f); },
            [](const std::string& s) { std::println("const std::string&: {}", s); }
            },
            var
        );
    }

    // -------------------------------------------------------------------

    void variant_13() {

        std::variant<int, double, std::string> var{ "Hello" };

        overloaded overloadSet {
            [](const int& i) { std::println("const int&: {}", i); },
            [](const double& f) { std::println("const double&: {}", f); },
            [](const std::string& s) { std::println("const std::string&: {}", s); }
        };

        std::visit(overloadSet, var);

        var = 123;

        std::visit(overloadSet, var);
    }
}

void main_variant()
{
    variant_01();
    variant_02();
    variant_03();
    variant_04();
    variant_05();
    variant_06();
    variant_07();
    variant_08();
    variant_09();
    variant_10();
    variant_11();
    variant_12();
    variant_13();
}

// =====================================================================================
// End-of-File
// =====================================================================================
