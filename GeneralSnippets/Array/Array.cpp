// =====================================================================================
// Array.cpp // std::array // std::to_array // std::span
// =====================================================================================

module;

#include <array>     // module implementation too unstable
#include <span>      // module implementation too unstable

module modern_cpp:class_array;

import std;

namespace {

    // -------------------------------------------------------------------
    // initialization

    void array_01() {

        // several variants how to initialize an array
        [[maybe_unused]]
        std::array<int, 5> arr1;                      // elements are uninitialized (indeterminate values)!

        std::array<int, 5> arr2{};                    // all elements are zero

        std::array<int, 5> arr3{ 1, 2, 3, 4, 5 };     // aggregate initialization (direct-list-initialization)

        std::array<int, 5> arr4 = { 1, 2, 3, 4, 5 };  // aggregate initialization (copy-list-initialization)

        std::array arr5 = { 1, 2, 3, 4, 5 };          // CTAD - type is deduced to std::array<int, 5>
    }

    // -------------------------------------------------------------------
    // assignment

    void array_02() {

        std::array<int, 5> arr{};

        arr = { 1, 2, 3, 4, 5 };       // assignment with move-assignment operator

        arr = { 9, 8, 7 };             // assignment with move-assignment operator, remaining elements are set to zero!

        // arr = { 0, 1, 2, 3, 4, 5 }; // doesn't compile, too many elements in initializer list!
    }

    // -------------------------------------------------------------------
    // exception handling

    void array_03() {

        // Exception handling:
        // 'at' does bounds checking, is therefore slower - but safer.
        // subscript operator [] does not do any bounds-checking:
        // If an invalid index is provided, undefined behaviour will happen.

        // use subscript operator to access array, works like you would expect
        std::array<int, 5> arr{ 1, 2, 3, 4, 5 };
        std::println("{}", arr[3]);

        // or
        std::println("{}", std::get<3>(arr));    // ok
        // std::println("{}", std::get<5>(arr)); // doesn't compile

        // undefined behaviour
        //std::println("{}", arr[5]);

        // valid index
        arr.at(2) = 33;

        // invalid index
        try {
            arr.at(9) = 10;
        }
        catch (const std::out_of_range&)
        {
            std::println("Wrong index used!");
        }

        for (auto elem : arr) {
            std::print("{} ", elem);
        }
        std::println();
    }

    // -------------------------------------------------------------------
    // passing std::array as parameter

    void print(const std::array<int, 5>& arr) {
        std::println("Length: {}", arr.size());
    }

    template<typename T, std::size_t Length>
    void print(const std::array<T, Length>& arr) {
        std::println("Length: {}", arr.size());
    }

    void array_04() {

        std::array<int, 5> arr1 = { 1, 2, 3, 4, 5 };
        print(arr1);

        std::array<int, 10> arr2 = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };
        print(arr2);
    }

    // -------------------------------------------------------------------
    // miscellaneous

    void array_05() {

        std::array<int, 5> arr{ 1, 2, 3, 4, 5 };

        // range-based for loop
        for (auto elem : arr) {
            std::println("{}", elem);
        }

        std::println("front: {}", arr.front());
        std::println("back:  {}", arr.back());

        arr.fill(123);
        for (auto elem : arr) {
            std::println("{}", elem);
        }
        std::println();
    }

    // -------------------------------------------------------------------
    // multidimensional arrays

    void array_06() {

        // multidimensional std::array
        std::array<std::array<int, 3>, 3> arr{
            {
                { 1, 2, 3 },
                { 4, 5, 6 },
                { 7, 8, 9 }
            }
        };

        for (std::size_t i{}; i != arr.size(); i++) {
            for (std::size_t j{}; j != arr[0].size(); j++) {
                std::print("{} ", arr[i][j]);
            }
            std::println();
        }

        // or

        for (const auto& row : arr) {
            for (int elem : row) {
                std::print("{} ", elem);
            }
            std::println();
        }
    }

    void display(const std::array<std::array<int, 3>, 3>& arr) {

        for (const auto& row : arr) {
            for (int elem : row) {
                std::print("{} ", elem);
            }
            std::println();
        }
    }

    void array_07() {

        // passing a multidimensional std::array to another function
        std::array<std::array<int, 3>, 3> arr
        {
            {
                { 11, 12, 13 },
                { 14, 15, 16 },
                { 17, 18, 19 }
            }
        };

        display(arr);
    }

    // -------------------------------------------------------------------
    // arrays of objects

    class Employee {
    public:
        std::size_t m_id{};
        std::string m_name;
        std::string m_role;
        std::size_t m_phone{};

        Employee() = default;

        Employee(std::size_t id, std::string name, std::string role, std::size_t phone)
            : m_id{ id }, m_name{ std::move(name) }, m_role{ std::move(role) }, m_phone{ phone }
        {}
    };

    void array_08() {

        // arrays of objects
        std::array<Employee, 2> employees
        {
            Employee{ 12345, "Sepp", "Engineer", 987654321 },
            Employee{ 54321, "Hans", "Manager", 123456789 }
        };

        for (const auto& [id, name, role, phone] : employees)
        {
            std::println("Id:    {}", id);
            std::println("Name:  {}", name);
            std::println("Role:  {}", role);
            std::println("Phone: {}", phone);
        }
    }

    // -------------------------------------------------------------------
    // assignment - comparison C-style array with std::array

    void array_09() {

        /* C-style array
        */

        std::string ca[4] = { "the", "quick", "brown", "fox" };

        // copying via operator= isn't supported:
        // array type 'std::string [4]' is not assignable
        std::string other[4];
        // other = ca;  

        // algorithm std::copy works
        std::copy(
            std::begin(ca),
            std::end(ca),
            std::begin(other)
        );

#pragma warning(push)
#pragma warning(disable : 5056)

        // Worse: operator== compiles, but does the "wrong" thing: address comparison!
        bool isEqual = (ca == other);

#pragma warning(pop)

        // works as expected - need to use a standard algorithm
        isEqual = std::equal(
            std::begin(ca),
            std::end(ca),
            std::begin(other),
            std::end(other)
        );
    }

    void array_10() {

        /* std::array
        */

        std::array<std::string, 4> arr{ "the", "quick", "brown", "fox" };

        // copying via operator= is supported ... in linear time
        std::array<std::string, 4> other;
        other = arr;

        // operator== compiles and does expected value comparison of all array elements!
        bool isEqual = (arr == other);
    }

    // -------------------------------------------------------------------
    // returning an array - comparison C-style array with std::array

    // returning a C-style

#pragma warning(push)
#pragma warning(disable : 4172)

    // error message also possible
// #pragma warning(error : 4172)

    // returning address of local variable or temporary C style array:
    // compiles, but using the result is undefined behaviour

    static int* createClassicArray()
    {
        int numbers[3] = { 1, 2, 3 };
        return numbers;
    }

#pragma warning(pop)

    // returning an std::array
    static std::array<int, 3> createModernArray()
    {
        std::array<int, 3> numbers = { 1, 2, 3 };
        return numbers;
    }

    void array_11()
    {
        // testing createClassicArray with C-style array
        int* result{ createClassicArray() };
        std::println("Result: {},{},{}", result[0], result[1], result[2]);
        // results can be correct, but that is absolutely coincidental

        // testing createModernArray with std::array
        std::array result2{ createModernArray() };
        std::println("Result: {},{},{}", result2[0], result2[1], result2[2]);
    }

    // -------------------------------------------------------------------
    // std::to_array
    // helper for creating a std::array from a C-array

    void array_20() {

        // type is deduced to std::array<char, 13>
        // Note: see std::array above
        auto arr1{ std::to_array("Hello C++ 20") };

        // type is deduced to std::array<char, 13>
        // Note: see std::array above
        auto arr2{ std::to_array<const char>("Hello C++ 20") };

        // type is deduced to std::array<int, 5>
        auto arr3{ std::to_array({ 1, 2, 3, 4, 5 }) };

        // type is deduced to std::array<long, 5>
        auto arr4{ std::to_array<long>({ 1, 2, 3, 4, 5 }) };

        // type is deduced to std::array<int, 5>
        int intNumbers[] { 1, 2, 3, 4, 5 };
        auto arr5{ std::to_array(intNumbers) };
    }

    // -------------------------------------------------------------------
    // std::span

    // demonstrating printArray with pointer parameter
    void printArray(const int* arr, std::size_t size) {

        std::println("Number of elements: {}", size);

        // note: range-based loop doesn't work for pointers
        for (std::size_t i{}; i != size; ++i) {
            std::println("{} ", arr[i]);
        }
        std::println();
    }

    void array_30() {

        int carr[]{ 1, 2, 3, 4, 5 };
        printArray(carr, std::size(carr));

        std::array arr{ 6, 7, 8, 9, 10 };
        printArray(arr.data(), arr.size());

        std::vector vec{ 1, 3, 5, 7, 9 };
        printArray(vec.data(), vec.size());
    }

    // --------------------------------------------------------------------
    // demonstrating printArray with std::span parameter

    void printArray(std::span<int> values) {

        std::println("Number of elements: {}", values.size());
        std::println("Size in bytes:      {}", values.size_bytes());

        // range-based loop works now
        for (auto elem : values) {
            std::println("{}", elem);
        }
        std::println();
    }

    void array_31() {

        int carr[]{ 1, 2, 3, 4, 5 };
        printArray(carr);

        std::array arr{ 6, 7, 8, 9, 10 };
        printArray(arr);

        std::vector<int> vec{ 1, 3, 5, 7, 9 };
        printArray(vec);

        // or
        printArray(std::span{ carr });
        printArray(std::span{ arr });
        printArray(std::span{ vec });
    }

    // --------------------------------------------------------------------
    // demonstrating std::span with const type

    void printArrayConst(std::span<const int> values) {

        std::println("Number of elements: {}", values.size());
        std::println("Size of span:       {}", values.size_bytes());

        for (auto& elem : values) {
            std::println("{}", elem);
        }
        std::println();
    }

    void array_32() {

        std::vector vec{ 1, 2, 3, 4, 5 };

        std::span<int> sp{ vec };   // non-owning view

        printArray(sp);

        vec.push_back(6);           // invalidates sp!

        printArray(sp);    
        printArray(vec);
        // printArray(std::span<int> { vec });
    }

    void array_33() {

        int carr[]{ 1, 2, 3, 4, 5 };
        printArrayConst(carr);

        std::array arr{ 6, 7, 8, 9, 10 };
        printArrayConst(arr);

        std::vector vec{ 1, 3, 5, 7, 9 };
        printArrayConst(vec);
    }
}

void main_array()
{
    array_01();
    array_02();
    array_03();
    array_04();
    array_05();
    array_06();
    array_07();
    array_08();
    array_09();
    array_10();
    array_11();
    array_20();
    array_30();
    array_31();
    array_32();
    array_33();
}

// =====================================================================================
// End-of-File
// =====================================================================================
