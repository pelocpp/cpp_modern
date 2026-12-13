// =====================================================================================
// SSO.cpp // SSO (Small String Optimization)
// =====================================================================================

module modern_cpp:sso;

import std;

void main_sso()
{
    auto size{ sizeof(std::string) };
    auto capacity{ std::string{}.capacity() };   // on common implementations, the capacity of an empty string equals the SSO capacity
    auto small { std::string(capacity, '*') };
    auto big{ std::string(capacity + 1, '#') };

    std::println("sizeof  : {}", size);
    std::println("Capacity: {}", capacity);
    std::println("Small   : {}", small.capacity());
    std::println("Big     : {}", big.capacity());
}

// =====================================================================================
// End-of-File
// =====================================================================================


