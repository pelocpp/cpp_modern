// =====================================================================================
// ConstExpr_CRC.cpp // Example from Fraunhofer-Institute for Integrated Circuits IIS
// =====================================================================================

/*
 * Fraunhofer-Institute for Integrated Circuits IIS
 * Am Wolfsmantel 33, 91058 Erlangen, Germany
 * www.iis.fraunhofer.de
 *
 * Application Center Wireless Sensor Systems
 * Sonntagsanger 1, 96450 Coburg, Germany
 *
 * Copyright Fraunhofer IIS, All rights reserved.
 */

module;

#include <cstdint>   // for std::uint8_t

module modern_cpp:const_expr;

import std;

namespace {

    // CRC-8 polynomial x^8 + x^2 + x + 1
    constexpr std::uint8_t CrcPolynomial{ 0x07 };
    constexpr std::size_t TableSize{ 256 };

    // Lookup table, computed by the compiler
    template<std::uint8_t POLYNOM>
    constexpr auto crcTable{
        [] () {
            std::array<std::uint8_t, TableSize> table{};
            for (int i = 0; i < TableSize; i++) {
                table[i] = i;
                for (int j = 0; j < 8; j++) {
                    if ((table[i] & 0x80) != 0) {
                        table[i] = (std::uint8_t)((table[i] << 1) ^ POLYNOM);
                    }
                    else {
                        table[i] <<= 1;
                    }
                }
            }
            return table;
        }()
    };

    constexpr auto tableBy10 = crcTable<10>;
    constexpr auto tableBy20 = crcTable<20>;

    static_assert(tableBy10 != tableBy20);

    // usable at compile time and at run time
    constexpr auto calcCRC(std::string_view data) {

        std::uint8_t checksum{};
        for (char ch : data) {
            auto byte{ static_cast<std::uint8_t>(ch) };
            checksum = crcTable<CrcPolynomial>[byte ^ checksum];
        }

        return checksum;
    }

    // tested by the compiler: standard check value for CRC-8
    static_assert(calcCRC("123456789") == 244);
}

void main_constexpr_crc()
{
    // 'constexpr' here forces evaluation at compile time
    constexpr std::uint8_t checksum{ calcCRC("Hello World") };
    std::println("Checksum is: {:#04x}", checksum);

    // print table
    for (std::size_t i{}; i != TableSize; ++i) {
        std::println("{:03}: {}", i, crcTable<CrcPolynomial>[i]);
    }
}

// =====================================================================================
// End-of-File
// =====================================================================================
