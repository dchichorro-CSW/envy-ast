/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp20_promotion_patterns.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.5 (R351).
********************************************************************************
*/

//@std c++20
/*
 * R351 (C++ 7.0.5): code the detector passes over. From C++20 a template's body is
 * parsed on this target even where nothing instantiates it, and the pattern of one is
 * judged nowhere, so a sum of two narrow unsigned parameters written there is not
 * reported whatever the standard the unit is compiled to (the feasibility review's
 * amendment 3). That sum is non-compliant by the letter, and passed over rather than
 * compliant: the evidence says Rule 7.0.5 is checked in part, a template nothing
 * instantiates outside the part (R351-evidence). And a defaulted comparison over narrow
 * members is written by the compiler: its body is implicit code, which no operator
 * anyone wrote is in, never visited.
 */
#include <compare>
#include <cstdint>

namespace corpus
{
    template<typename T>
    std::int32_t never_instantiated(std::uint8_t first, std::uint8_t second, T)
    {
        return first + second;
    }

    struct Pair
    {
        std::uint8_t  first;
        std::uint16_t second;

        bool                 operator==(const Pair&) const  = default; //@ R425
        std::strong_ordering operator<=>(const Pair&) const = default;
    };

    bool compare(const Pair& left, const Pair& right)
    {
        return (left == right) || (left < right);
    }
} // namespace corpus
