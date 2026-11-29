/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: b.cpp
* Description: Source file of the whole-program case c_cpp_declared_types.
********************************************************************************
*/

#include "b.hpp"

namespace corpus
{
    char sized(char given)
    {
        return given;
    }

    std::int32_t reads()
    {
        return measure() + guarded();
    }
} // namespace corpus
