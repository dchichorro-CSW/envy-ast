/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: a.cpp
* Description: Source file of the whole-program case c_cpp_declared_types.
********************************************************************************
*/

#include "a.hpp"

namespace corpus
{
    std::int32_t measure()
    {
        return 0;
    }

    std::int32_t sized(std::int32_t given)
    {
        return given;
    }

    [[noreturn]] void halt()
    {
        while (true)
        {
        }
    }

    std::int32_t guarded() noexcept
    {
        return 0;
    }
} // namespace corpus
