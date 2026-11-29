// =====================================================================================
// Optional.cpp // std::optional
// =====================================================================================

module;

#include <print>      // module implementation too unstable

module modern_cpp:optional;

import std;

namespace {

    // =================================================================================
    // Introduction

    void optional_01() {

        std::optional<int> someValue{ 123 };

        if (someValue.has_value()) {
            std::println("Value: {}", someValue.value());   // value() throws std::bad_optional_access on an empty optional (!)
        }

        if (someValue) {
            // providing an interface similar to smart pointers
            std::println("Value: {}", *someValue);          // * and -> are undefined behavior on an empty optional (!)
        }

        someValue = std::nullopt;

        if (someValue.has_value()) {
            std::println("Value: {}", someValue.value());
        }
        else {
            std::println("std::optional variable does not contain a value!");
        }
    }

    void optional_02() {

        // direct
        std::optional<int> oInt{ 10 };
        std::optional oIntDeduced{ 10 };    // type deduction rules

        // make_optional
        auto optDouble{ std::make_optional(3.0) };
        auto optComplex{ std::make_optional<std::complex<double>>(3.0, 4.0) };

        // in_place
        std::optional<std::complex<double>> optComplex2{ std::in_place, 3.0, 4.0 };

        // constructs the vector in place, using its std::initializer_list constructor
        std::optional<std::vector<int>> oVec{ std::in_place, { 1, 2, 3 } };

        std::optional<std::string> nickname{ "Jack" };
        std::println("{}", nickname.value());            // Ok: contains a value

        nickname.reset(); // now empty

        try
        {
            std::println("{}", nickname.value());        // no value exists
        }
        catch (const std::bad_optional_access&)
        {
            std::println("No nickname");
        }
    }

    // =================================================================================
    // Using std::optional to represent the absence of a value

    class Contact
    {
    private:
        std::optional<std::string> m_phone;

    public:
        void setPhone(const std::string& phone) { m_phone = phone; }

        const std::optional<std::string>& getPhone() const { return m_phone; }
    };

    void optional_03() {

        Contact contact;

        if (const auto& phone = contact.getPhone()) {
            std::println("Number: {}", phone.value());
        }
        else {
            std::println("No Number found!");
        }

        contact.setPhone("123456789");

        if (const auto& phone = contact.getPhone()) {
            std::println("Number: {}", phone.value());
        }
        else {
            std::println("No Number found!");
        }
    }

    // =================================================================================
    // Using optionals as return value / std::optional<T>::value_or()

    std::optional<double> divide(double a, double b) {

        if (b != 0.0) { 
            return a / b; 
        }

        return std::nullopt;
    }

    void optional_04() {

        auto result{ divide(1.0, 3.0) };

        if (result.has_value()) {
            std::println("Result: {}", result.value());
        }
        else {
            std::println("Division by zero!");
        }

        result = divide(1.0, 0.0);

        if (result.has_value()) {
            std::println("Result: {}", result.value());
        }
        else {
            std::println("Division by zero!");
        }

        // Alternatively you can use std::optional<T>::value_or()
        // to use either the result or a default value

        result = divide(1.0, 1.0);
        const double defaultValue{};
        auto value{ result.value_or(defaultValue) };
        std::println("Result (or default value): {}", value);
    
        result = divide(1.0, 0.0);
        value = result.value_or(defaultValue);
        std::println("Result (or default value): {}", value);
    }

    // =================================================================================
    // Demonstrating Monadic Interface for std::optional

    struct User
    {
        std::string name;
        std::optional<std::string> email;  // not every user has an email address
    };

    const std::map<std::size_t, User> database =
    {
        { 1, User{ "Sepp", "sepp@gmx.de" } },
        { 2, User{ "Anton", std::nullopt } },               // no email address available
        { 3, User{ "Hubert", "hubert@GMAIL.COM" } },
        { 4, User{ "Franz", "www.franzschneider.com" } }    // wrong format of email address
    };

    std::optional<User> findUser(std::size_t id) {

        if (auto it = database.find(id); it != database.end()) {
            return it->second;
        }

        return std::nullopt;
    }

    std::optional<std::string> emailDomain(const std::string& email) {

        auto at = email.find('@');
        if (at == std::string::npos) {
            return std::nullopt;
        }

        return email.substr(at + 1);
    }

    std::string toLower(std::string s) {

        std::transform(
            s.begin(),
            s.end(),
            s.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); }
        );

        return s;
    }

    std::optional<std::string> domainOf(std::size_t id) {

        return findUser(id)                                          // -> std::optional<User>
            .and_then([](const User& user) { return user.email; })   // -> std::optional<std::string>
            .and_then(emailDomain)                                   // -> std::optional<std::string>
            .transform(toLower);                                     // std::string -> std::string, re-wrapped
    }

    void optional_05()
    {
        for (std::size_t id : { 0, 1, 2, 3, 4, 5 }) {

            auto domain = domainOf(id).or_else(
                [] () -> std::optional<std::string> {
                     return std::nullopt;
                }
            );

            std::println("{}: {}", id, domain.value_or("<none>"));
        }
    }
}

void main_optional()
{
    optional_01();  // standard creation
    optional_02();  // more creation options
    optional_03();  // usage as a return type of a method
    optional_04();  // has_value(), value() and value_or()
    optional_05();  // demonstration of the monadic interface
}

// =====================================================================================
// End-of-File
// =====================================================================================
