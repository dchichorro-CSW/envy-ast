/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_bit_operands_dependent.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.4 (R350).
********************************************************************************
*/

/*
 * R350 non-compliant — MISRA C++:2023 Rule 7.0.4 in templates whose instantiations are
 * built-in bit operations. The pattern is not asked where an operand's type or a
 * shift operand's value depends on a parameter; each instantiation is, and reports at
 * the pattern's place: a signed left operand once the type is known, a right operand
 * that is signed beside an unsigned one, a count out of range once the value is known,
 * and a constant left operand that reaches the sign bit.
 */
#include <cstdint>

namespace corpus
{
template <typename T>
T doubled(T value)
{
    return value << 1; //@ R350
}

template <typename T>
std::uint32_t mixed(T left, std::int32_t right)
{
    return left | right; //@ R350 R351
}

template <std::int32_t N>
std::uint32_t scaled(std::uint32_t value)
{
    return value << N; //@ R350
}

template <std::int32_t N>
std::int32_t high_bit()
{
    return N << 31; //@ R350
}

std::int32_t drive()
{
    const std::int32_t  a = doubled<std::int32_t>(4);
    const std::uint32_t b = mixed<std::uint32_t>(1U, 2);
    const std::uint32_t c = scaled<40>(1U);

    return a + high_bit<1>() + static_cast<std::int32_t>(b + c);
}
} // namespace corpus
