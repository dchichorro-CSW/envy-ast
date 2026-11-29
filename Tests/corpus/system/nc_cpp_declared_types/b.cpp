/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.cpp
* Description: Source file of the whole-program case nc_cpp_declared_types.
********************************************************************************
*/

#include "b.hpp"

namespace corpus
{
    std::int32_t reads()
    {
        // sized() returns char, which the addition promotes to int — the
        // numeric value of a character, which Rule 7.0.3 refuses.
        return static_cast<std::int32_t>(width) + sized('a');   //@ R349
    }
} // namespace corpus
