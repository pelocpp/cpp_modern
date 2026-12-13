// =====================================================================================
// InitializerList.cpp // std::initializer_list
// =====================================================================================

module modern_cpp:initializer_list;

import std;

namespace {

    // function using std::initializer_list and std::for_each
    int adder (std::initializer_list<int> list)
    {
        int result{};

        std::for_each(
            list.begin(),
            list.end(),
            [&result](int value) {
                result += value; 
            }
        );
        
        return result;
    }

    // function using std::initializer_list with a range based loop
    void print (std::initializer_list<int> list) {

        for (const auto& value : list) {
            std::print("{} - ", value);
        }
        std::println();
    }

    void initializer_list_01() {

        // testing functions expecting lists in function call
        int sum = adder({ 1, 2, 3, 4, 5 });
        std::println("{}", sum);

        print({ 1, 2, 3, 4, 5 });
    }

    // =================================================================================

    void initializer_list_02() {

        std::initializer_list<int> list{ 1, 2, 3, 4, 5 };
        std::vector<int> vec{ list };
    }

    // =================================================================================

    // helper class Point
    class Point {
    public:
        // c'tors
        Point() : Point{ 0.0, 0.0 } {}
        Point(double x, double y) : m_x{ x }, m_y{ y } {}

        // getter
        double X() const { return m_x; }
        double Y() const { return m_y; }

    private:
        double m_x;
        double m_y;
    };

    // classes using std::initializer_list
    class Polygon {
    public:
        Polygon(std::initializer_list<Point> points)
            : m_points{ points }
        {}

    private:
        std::vector<Point> m_points;
    };

    void initializer_list_03() {

        Polygon polygon
        {                          // c'tor Polygon - using brace initialization syntax
            {                      // braces for std::initializer_list<Point> object
                { 45.0, 45.0 },    // c'tor Point - using brace initialization syntax
                { 60.0, 60.0 },    // c'tor Point - using brace initialization syntax
                { 120.0, 120.0 },
                { 180.0, 180.0 }
            }
        };

        // same example - without additional braces around the initializer-list argument
        Polygon polygon2
        {                          // c'tor Polygon - using brace initialization syntax
            { 45.0, 45.0 },        // c'tor Point - using brace initialization syntax
            { 60.0, 60.0 },        // c'tor Point - using brace initialization syntax
            { 120.0, 120.0 },
            { 180.0, 180.0 }
        };
    }

    // =================================================================================

    // container-like class: testing precedence of constructors
    class TinyContainer {
    public:
        TinyContainer() {}
        TinyContainer(int value) {}
        TinyContainer(std::initializer_list<int>) {}
    };

    void initializer_list_04() {

        TinyContainer tc0;                  // TinyContainer::TinyContainer()
        TinyContainer tc1{ 1, 2, 3, 4 };    // TinyContainer::TinyContainer(std::initializer_list<int>)
        TinyContainer tc2{ 1 };             // TinyContainer::TinyContainer(std::initializer_list<int>)
        TinyContainer tc3(1);               // TinyContainer::TinyContainer(int)
        TinyContainer tc4{ };               // TinyContainer::TinyContainer() - default constructor (empty initializer list)
    }

    // =================================================================================

    // delegating templated std::initializer_list to range based loop
    template<typename T>
    void printEx(std::initializer_list<T> list) {

        for (const auto& value : list) {
            std::print("{} - ", value);
        }
        std::println();
    }

    // delegating templated std::initializer_list to std::for_each with lambda
    template<typename T>
    void printExEx(std::initializer_list<T> list) {

        std::print("Beginning of list: ");

        std::for_each(
            list.begin(),
            list.end(),
            [](const T& elem) {
                std::print("{} - ", elem);
            }
        );

        std::println(" End of list.");
    }

    void initializer_list_05() {

        // testing generic functions expecting lists
        printEx({ 11, 12, 13, 14, 15 });

        std::println("--------------------------------");

        printEx({ 'a', 'b', 'c' });        // template argument T can be deduced automatically
        printEx<char>({ 'a','b', 'c' });   // template argument T specified explicitly
        printEx<int>({ 'A', 'B', 'C' });
        printEx({ "ABC", "DEF", "GHI" });
        printEx<std::string>({ "ABC", "DEF", "GHI" });
        printEx<std::string>({ std::string("RST"), std::string("UVW"), std::string("XYZ") });

        std::println("--------------------------------");

        printExEx({ 'a', 'b', 'c' });        // template argument T can be deduced automatically
        printExEx<char>({ 'a','b', 'c' });   // template argument T specified explicitly
        printExEx<int>({ 'A', 'B', 'C' });
        printExEx({ "ABC", "DEF", "GHI" });
        printExEx<std::string>({ "ABC", "DEF", "GHI" });
        printExEx<std::string>({ std::string("RST"), std::string("UVW"), std::string("XYZ") });
    }
}

void main_initializer_list()
{
    initializer_list_01(); 
    initializer_list_02();
    initializer_list_03();
    initializer_list_04();
    initializer_list_05();
}

// =====================================================================================
// End-of-File
// =====================================================================================
