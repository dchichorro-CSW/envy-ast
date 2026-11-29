/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_conversion_signedness.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

/*
 * R351 — MISRA C++:2023 Rule 7.0.5: the usual arithmetic conversions make a signed
 * operand unsigned, or an unsigned one signed.
 *
 * A signed operand meeting an unsigned one of int's rank or wider becomes unsigned,
 * which is a finding unless it is a compile-time constant that is not negative -- the
 * first exception; and a known negative constant says so in its message. An unsigned
 * operand meeting a wider signed one becomes signed, which no exception covers, an
 * unsigned constant included. The left side of a compound assignment is read as the
 * left operand of 'a op b'. A default argument is judged once, where it is written. The
 * rule names no exclusion for an operand nothing evaluates, so one inside sizeof is
 * reported (R351-D5). And two operands a project macro writes are two findings at the
 * macro's expansion, told apart by the role each message names.
 */
#include <cstddef>
#include <cstdint>

#define CORPUS_SUM(a, b) ((a) + (b)) //@ R436

namespace corpus
{
    constexpr std::int32_t kNegative = -1;

    std::int32_t defaulted(std::int32_t value = static_cast<std::uint8_t>(3) + 1); //@ R351

    std::int32_t signedness(std::int32_t s32, std::int64_t s64, std::uint32_t u32,
                            std::size_t size, std::uint8_t u8a, std::uint8_t u8b, bool b)
    {
        std::int32_t total = 0;

        total += static_cast<std::int32_t>(s32 + 5U);  //@ R351
        total += static_cast<std::int32_t>(s64 + 5U);  //@ R351
        total += static_cast<std::int32_t>(s64 + u32); //@ R351
        total += static_cast<std::int32_t>(u32 + -1);  //@ R351

        if (u32 == kNegative) //@ R351
        {
            total += 1;
        }

        for (std::int32_t index = 0; index < size; ++index) //@ R351 R384
        {
            total += 2;
        }

        total += static_cast<std::int32_t>(b ? s32 : u32); //@ R351

        u32 -= s32; //@ R351 R302

        total += static_cast<std::int32_t>(sizeof(u8a + u8b)); //@ R351 R351
        total += CORPUS_SUM(u8a, u8b);                          //@ R351 R351

        return total + defaulted();
    }
} // namespace corpus
