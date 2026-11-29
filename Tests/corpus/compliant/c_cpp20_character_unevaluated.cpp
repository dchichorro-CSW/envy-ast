/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp20_character_unevaluated.cpp
* Description: Compliant case for MISRA C++:2023 Rule 7.0.3 (R349).
********************************************************************************
*/

//@std c++20
/*
 * R349 (C++ 7.0.3) compliant: a character's numeric value used only in operands nothing
 * evaluates, which the rule excludes outright -- sizeof, decltype, a requires-
 * expression's requirements, and typeid of an operand that is not a polymorphic object.
 * A decltype operand is reached by the traversal, as part of a type, and until
 * 2026-10-21 the unevaluated-operand test read statements only, so the first line below
 * was two findings (the feasibility review of Rule 7.0.5).
 */
#include <cstdint>
#include <typeinfo>

namespace corpus
{
    template<typename T>
    bool addable(T value)
    {
        return requires { value + 'a'; };
    }

    std::int32_t unevaluated(char letter)
    {
        using Sum = decltype(letter + 'a');

        const Sum           zero  = 0;
        const std::int32_t  width = static_cast<std::int32_t>(sizeof(letter + 'a'));
        const std::type_info& kind = typeid(letter + 'a');

        return zero + width + (addable(letter) ? 1 : 0) + ((kind == typeid(Sum)) ? 1 : 0);
    }
} // namespace corpus
