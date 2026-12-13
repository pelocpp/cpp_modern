// =====================================================================================
// Tuple.cpp // std::tuple
// =====================================================================================

module modern_cpp:tuple;

import std;

namespace {

    // =======================================================
    // demonstrating simple operations on a std::tuple

    void tuples_01()
    {
        // declaring tuple 
        std::tuple <char, int, double> values;

        // assigning values to tuple using std::make_tuple
        values = std::make_tuple('A', 123, 123.456);

        // just in one statement
        std::tuple<char, int, double> anotherValues{ 'A', 123, 123.456 };

        // using CTAD
        std::tuple moreValues{ 'A', 123, 123.456 };

        // accessing tuple values using std::get
        {
            auto value1{ std::get<0>(values) };
            auto value2{ std::get<1>(values) };
            auto value3{ std::get<2>(values) };

            std::print("The values of tuple are : ");
            std::println("{} - {} - {}", value1, value2, value3);
        }

        // use std::get to change single values of a tuple 
        std::get<0>(values) = 'M';
        std::get<2>(values) = 135.79;

        // printing tuple values again
        {
            auto value1{ std::get<0>(values) };
            auto value2{ std::get<1>(values) };
            auto value3{ std::get<2>(values) };

            std::print("The modified values of tuple are : ");
            std::println("{} - {} - {}", value1, value2, value3);
        }
    }

    // =======================================================
    // demonstrating use of std::vector with std::tuple elements

    using Row = std::tuple<int, char, double, std::string>;

    static std::string rowToString(const Row& row)
    {
        int id = std::get<0>(row);
        char abbr = std::get<1>(row);
        double val = std::get<2>(row);
        std::string name = std::get<3>(row);

        return std::format("Id: {}, {}, {}, {}", id, abbr, val, name);
    }

    void tuples_02()
    {
        Row row1{ 10, 'A', 1.11, "Mueller" };
        Row row2{ 11, 'B', 2.22, "Sepp" };
        Row row3{ 12, 'C', 3.33, "Hans" };

        std::vector<Row> mySheet{ row1, row2, row3 };

        for (const Row& row : mySheet) {
            std::println("{}", rowToString(row));
        }
    }

    // =======================================================
    // same example, but using C++ 17 structured binding

    void tuples_03()
    {
        Row row1{ 10, 'A', 1.11, "Mueller" };
        Row row2{ 11, 'B', 2.22, "Sepp" };
        Row row3{ 12, 'C', 3.33, "Hans" };

        std::vector<Row> mySheet{ row1, row2, row3 };

        // C++ 17: Structured Binding
        // the names refer to the elements, no copy
        {
            const auto& [id, abbr, val, name] = mySheet[0];

            std::println("Id:    {}", id);
            std::println("Abbr:  {}", abbr);
            std::println("Value: {}", val);
            std::println("Name:  {}", name);
        }

        // C++ 17: Structured Binding & Range based for loop
        {
            for (const auto& [id, abbr, val, name] : mySheet)
            {
                std::println("Id:    {}", id);
                std::println("Abbr:  {}", abbr);
                std::println("Value: {}", val);
                std::println("Name:  {}", name);
            }
        }
    }

    void tuples_04()
    {
        Row row1{ 10, 'A', 1.11, "Mueller" };
        Row row2{ 11, 'B', 2.22, "Sepp" };
        Row row3{ 12, 'C', 3.33, "Hans" };

        std::vector<Row> mySheet{ row1, row2, row3 };

        int id{};
        char abbr{};
        double val{};
        std::string name;

        // copies into existing variables - no references (!)
        std::tie(id, abbr, val, name) = mySheet[0];

        // or (note: std::ignore)
        // 
        // std::tie(id, std::ignore, val, name) = mySheet[0];

        std::println("Id:    {}", id);
        std::println("Abbr:  {}", abbr);
        std::println("Value: {}", val);
        std::println("Name:  {}", name);

        for (const auto& row : mySheet)
        {
            std::tie(id, abbr, val, name) = row;

            std::println("Id:    {}", id);
            std::println("Abbr:  {}", abbr);
            std::println("Value: {}", val);
            std::println("Name:  {}", name);
        }
    }

    // =======================================================
    // retrieving number of elements of a std::tuple

    void tuples_05()
    {
        // declaring tuple 
        std::tuple <char, int, double> values{ 'A', 123, 123.456 };

        // retrieve number of elements with std::tuple_size
        std::println("std::tuple size: {}",
            std::tuple_size<decltype(values)>::value
        );

        // or
        using MyTuple = std::tuple<char, int, double>;
        std::println("std::tuple size: {}",
            std::tuple_size<MyTuple>::value
        );

        // or
        std::println("std::tuple size: {}", 
            std::tuple_size<std::tuple<char, int, double>>::value
        );
    }
}

void main_tuple()
{
    tuples_01();
    tuples_02();
    tuples_03();
    tuples_04();
    tuples_05(); 
}

// =====================================================================================
// End-of-File
// =====================================================================================
