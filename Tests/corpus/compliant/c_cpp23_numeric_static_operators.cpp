/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp23_numeric_static_operators.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.6 (R352).
********************************************************************************
*/

//@std c++23
/*
 * R352 (C++ 7.0.6) compliant: C++23's static call and subscript operators, given
 * arguments of exactly their parameters' types. Clang keeps the object as the call's
 * first argument even where the operator is static, so the arguments are paired with the
 * parameters from the second one (the feasibility review's amendment 1); paired from the
 * first, each was read against the parameter before it.
 */
#include <cstdint>

namespace corpus
{
    struct Caller
    {
        static void operator()(std::int64_t first, std::uint8_t second);
    };

    struct Table
    {
        static std::int32_t operator[](std::int64_t row, std::uint8_t column);
    };

    std::int32_t use(std::int64_t s64, std::uint8_t u8)
    {
        const Caller caller{};
        const Table  table{};

        caller(s64, u8);

        return table[s64, u8];
    }
} // namespace corpus
