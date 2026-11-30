/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp20_numeric_guards.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.6 (R352).
********************************************************************************
*/

//@std c++20
/*
 * R352 (C++ 7.0.6): three C++20 shapes it does not report. A requires-expression's
 * requirements are never evaluated, so nothing in them is passed (the feasibility
 * review's amendment 3); a bit-field whose width depends on a template parameter has no
 * width to read until the template is instantiated, and its default member initializer is
 * not judged in the pattern (amendment 2); and a template nothing instantiates, parsed on
 * this target from C++20, is judged nowhere -- its int returned as an 8-bit unsigned type
 * is non-compliant by the letter and passed over, which is why the evidence says Rule
 * 7.0.6 is checked in part (R352-evidence).
 */
#include <cstdint>

namespace corpus
{
    void take(std::int32_t value);

    template<typename T>
    bool callable(T value)
    {
        if constexpr (requires { take(value); })
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    template<std::uint32_t N>
    struct Field
    {
        std::uint32_t wide : N = 0xFFFFFFFFU; //@ R404
    };

    template<typename T>
    std::uint8_t never_instantiated(std::int32_t value, T)
    {
        return value;
    }

    bool drive()
    {
        return callable(std::uint8_t{ 1U }) && callable(std::int64_t{ 2 });
    }
} // namespace corpus
