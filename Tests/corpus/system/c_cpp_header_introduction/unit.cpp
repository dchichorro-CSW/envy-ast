/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: unit.cpp
* Description: Source file of the whole-program case c_cpp_header_introduction.
********************************************************************************
*/

#include "header.hpp"

namespace corpus
{
    namespace
    {
        // Not wanted outside this file, so it is given internal linkage rather
        // than a header declaration.
        std::int32_t doubled(std::int32_t given)
        {
            return given * 2;
        }
    } // namespace

    std::int32_t bump(std::int32_t count)
    {
        return doubled(count) + 1;
    }

    std::int32_t reading(std::int32_t count)
    {
        return count;
    }
} // namespace corpus
