// =====================================================================================
// Transform.cpp // std::transform
// =====================================================================================

module;

#include <iterator>   // module implementation too unstable

module modern_cpp:transform;

import std;

namespace {

    void transform_01()
    {
        // very simple phone book
        std::println("List of Entries:");

        std::unordered_map<std::string, std::size_t> phonebook
        {
            { "Hans Meier" ,     12345678 },
            { "Franz Schneider", 81726354 },
            { "Hubert Mueller",  87654321 }
        };

        for (const auto& [name, number] : phonebook) {
            std::println("{}: {}", name, number);
        }

        std::vector<std::string> names(phonebook.size());  // set size of vector (!)

                                                           // transform overwrites existing elements, it does not append

        // std::transform on a single range - retrieve names from phonebook
        std::transform(
            phonebook.begin(),
            phonebook.end(),
            names.begin(),                  // beginning of the destination range
            [](const auto& entry) {
                return entry.first;
            }
        );

        std::println("List of Persons:");
        for (const auto& name : names) {
            std::println("Name: {}", name);
        }
    }

    void transform_02()
    {
        // very simple phone book
        std::println("List of Entries:");

        std::unordered_map<std::string, std::size_t> phonebook
        {
            { "Hans Meier" ,      12345678 },
            { "Franz Schneider",  81726354 },
            { "Hubert Mueller",   87654321 }
        };

        for (const auto& [name, number] : phonebook) {
            std::println("{}: {}", name, number);
        }

        std::vector<std::string> names;        // empty vector (!)

        // std::transform on a single range - retrieve names from phonebook
        std::transform(
            phonebook.begin(),
            phonebook.end(),
            std::back_inserter(names),         // back_inserter needed (!)
            [](const auto& entry) {
                return entry.first;
            }
        );

        std::println("List of Persons:");
        for (const auto& name : names) {
            std::println("Name: {}", name);
        }
    }

    void transform_03()
    {
        std::vector<std::string> persons
        {
            { "Hans Meier" },
            { "Hubert Mueller" },
            { "Franz Schneider" }
        };

        std::vector<std::size_t> numbers{ 12345678, 87654321, 81726354 };

        std::unordered_map<std::string, std::size_t> contacts;

        // std::transform on two ranges - create contacts from separate information
        std::transform(
            persons.cbegin(),
            persons.cend(),
            numbers.cbegin(),
            std::inserter(contacts, contacts.end()),
            [](const std::string& person, std::size_t number) {
                return std::pair{ person, number };
            }
        );

        std::println("List of Contacts:");
        for (const auto& [name, number] : contacts) {
            std::println("{}: {}", name, number);
        }
    }
}

void main_transform()
{
    transform_01();
    transform_02();
    transform_03();
}

// =====================================================================================
// End-of-File
// =====================================================================================
