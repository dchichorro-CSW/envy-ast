/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_numeric_initialization.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 7.0.6 (R352).
********************************************************************************
*/

/*
 * R352 — MISRA C++:2023 Rule 7.0.6 over the assignments that are not '=': returning by
 * value, a default member initializer and a member initializer, the elements of an
 * aggregate and of an array -- brace elision included -- and a range-based for's
 * variable, each judged by the ordinary clauses.
 *
 * The standard's own aggregate, written afresh: of three elements initialized from a
 * narrow sum, a narrow sum and a narrow name, only the middle one widens a computed value
 * into a 64-bit member. A lambda's return is its own function's. A range-based for's
 * variable is initialized from the element the iterator designates, which is read as
 * named (R352-D6): widening it is compliant, and narrowing it is not.
 */
#include <cstdint>
#include <vector>

namespace corpus
{
    struct Triple
    {
        std::int32_t x;
        std::int64_t y;
        std::int64_t z;
    };

    struct Defaults
    {
        explicit Defaults(std::int32_t s32) : scaled(s32 * 2) //@ R352
        {
        }

        static std::int32_t seed();

        std::int64_t scaled;
        std::int64_t doubled = seed() + 1; //@ R352
    };

    std::int64_t widened(std::int32_t s32)
    {
        return s32 + 1; //@ R352
    }

    std::uint8_t too_large()
    {
        return 256; //@ R352
    }

    float lambda_return(double d64)
    {
        const auto halve = [d64]() -> float { return d64 / 2.0; }; //@ R352

        return halve();
    }

    std::int64_t elements(std::int16_t s16, std::int32_t s32, const std::vector<std::int32_t>& values)
    {
        const Triple       triple{ s16 + s16, s16 + s16, s16 }; //@ R352
        const std::int64_t grid[2][2] = { 1, 2, s32 + s32, 4 };  //@ R352 R399
        std::int64_t       total = triple.y + grid[1][0];

        for (const std::int16_t value : values) //@ R352
        {
            total += value;
        }

        return total;
    }
} // namespace corpus
