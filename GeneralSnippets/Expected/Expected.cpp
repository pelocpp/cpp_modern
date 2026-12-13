// =====================================================================================
// Expected.cpp // std::expected
// =====================================================================================

module modern_cpp:expected;

import std;

namespace {

    //==================================================================================
    // classical implementations with error handling: using return codes
    
    bool divideReturnCode(double numerator, double denominator, double& result, std::string& error) {

        if (denominator == 0.0) {
            error = "Error: Division by zero";
            return false;
        }

        result = numerator / denominator;
        return true;
    }

    //==================================================================================
    // classical implementations with error handling: using exceptions

    double divideException(double numerator, double denominator) {

        if (denominator == 0.0) {
            throw std::runtime_error("Error: Division by zero");
        }

        return numerator / denominator;
    }

    void testClassicErrorHandling()
    {
        // -------------------------------------------------------------------
        // demonstrating use of return codes

        double result{};
        std::string error{};

        bool success{ divideReturnCode(10, 0, result, error) };
        if (!success) {
            std::println("{}", error);
        }

        // -------------------------------------------------------------------
        // demonstrating use of exception handling

        try
        {
            auto result = divideException(10, 0);
        }
        catch (const std::runtime_error& error)
        {
            std::println("{}", error.what());
        }
        catch (const std::exception& error)
        {
            std::println("{}", error.what());
        }
    }

    //==================================================================================
    // std::expected

    std::expected<double, std::string> divide(double numerator, double denominator) {

        if (denominator == 0.0) {
            return std::unexpected{ "Error: Division by zero" };
        }

        return numerator / denominator;
    }

    void expected_01()
    {
        auto numerator = 10.0;
        auto denominator = 2.5;

        auto result = divide(numerator, denominator);

        if (result.has_value()) {
            std::println("{} / {} = {}", numerator, denominator, result.value());
        }

        denominator = 0.0;

        result = divide(numerator, denominator);

        if (!result.has_value()) {
            std::println("{}", result.error());
        }
    }

    //==================================================================================
    // and_then

    auto square(auto value) {
        return value * value;
    }

    std::expected<double, std::string> squareIfDivisionSuccessful(double numerator, double denominator) {

        auto result{ divide(numerator, denominator) };

        auto squareResult{ result.and_then(
            [](auto value) {
                return std::expected<double, std::string>{ square(value) };
            })
        };

        return squareResult;
    }

    std::expected<double, std::string> squareIfDivisionSuccessfulEx(double numerator, double denominator) {

        return divide(numerator, denominator).and_then(
            [](auto value) {
                return std::expected<double, std::string>(square(value));
            }
        );
    }
 
    void expected_02()
    {
        auto numerator = 10.0;
        auto denominator = 2.5;

        auto result = squareIfDivisionSuccessful(numerator, denominator);

        if (result.has_value()) {
            std::println("Square: {}", result.value());
        }

        denominator = 0.0;

        result = squareIfDivisionSuccessful(numerator, denominator);

        if (!result.has_value()) {
            std::println("{}", result.error());
        }

        denominator = 2.5;

        result = squareIfDivisionSuccessfulEx(numerator, denominator);

        if (result.has_value()) {
            std::println("Square: {}", result.value());
        }

        denominator = 0.0;

        result = squareIfDivisionSuccessfulEx(numerator, denominator);

        if (!result.has_value()) {
            std::println("{}", result.error());
        }
    }

    //==================================================================================
    // transform

    void expected_03()
    {
        auto numerator = 10.0;
        auto denominator = 2.5;

        // using transform to apply a transformation to the value if it exists
        auto result = divide(numerator, denominator).transform([](auto value) {
            return value + 1;
            }
        );

        // check result
        if (result.has_value()) {
            std::println("Result: {}", result.value());
        }

        denominator = 0.0;

        result = divide(numerator, denominator).transform([](auto value) {
            return value + 1;
            }
        );

        // check result
        if (!result.has_value()) {
            std::println("{}", result.error());
        }
    }

    //==================================================================================
    // more chaining

    // add five
    double addFive(double value) {
        return value + 5;
    }

    // to the power of three
    double powerOfThree(double value) {
        return value * value * value;
    }

    // now we are calling a dangerous function
    std::expected<double, std::string> russianRoulette(double value) {

        if (std::fmod(value, 2.0) == 0.0) {
            return std::unexpected{ "Error: Value is multiple of Two" };
        }
        else {
            return value;
        }
    }

    void expected_04()
    {
        auto numerator = 20.0;
        auto denominator = 2.5;         // success
        // auto denominator = 20.0;     // error

        auto result = divide(numerator, denominator)
            .transform(addFive)
            .transform(powerOfThree)
            .and_then(russianRoulette)
            .transform(powerOfThree);

        // check
        if (result.has_value()) {
            std::println("Final Result: {}", result.value());
        }
        else {
            std::println("{}", result.error());
        }
    }

    void expected_05()
    {
        auto numerator = 20.0;
        auto denominator = 0.0;

        // use 'or_else' to handle errors
        auto errorResult = divide(numerator, denominator)
            .or_else([](const std::string& error) {
                std::println("{}", error);
                return std::expected<double, std::string>(0.0); // providing a default value
            }
        );

        // no more check necessary
        std::println("Result: {}", errorResult.value());
    }
}

void main_expected()
{
    expected_01();   // std::expected
    expected_02();   // and_then
    expected_03();   // transform
    expected_04();   // chaining of 'and_then'
    expected_05();   // chaining with or_else
}

// =====================================================================================
// End-of-File
// =====================================================================================
