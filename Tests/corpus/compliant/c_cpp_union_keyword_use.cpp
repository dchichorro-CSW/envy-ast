/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_union_keyword_use.cpp
* Description: Compliant case for MISRA C++:2023 Rule 12.3.1 (R407).
********************************************************************************
*/

// R407 (C++ 12.3.1): the uses of a union that raise no finding of their own. A union
// the unit defines is reported once, at its definition, whatever spells its name later
// -- with the keyword or without it. A vendor's union named without the keyword, or
// through its typedef, does not write the keyword at all.
#include <cstdint>
#include "c_cpp_union_keyword_use.h"

namespace corpus
{
    union Local //@ R407
    {
        std::int32_t integer;
        float        real;
    };

    std::int32_t sizes(const union Local& value, const vendor_word& word,
                       const vendor_word_t& alias)
    {
        Local copy = value;

        return static_cast<std::int32_t>(sizeof(union Local)) + copy.integer +
               static_cast<std::int32_t>(word.integer) + static_cast<std::int32_t>(alias.integer);
    }
} // namespace corpus
