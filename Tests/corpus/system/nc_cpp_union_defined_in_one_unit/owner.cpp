/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: owner.cpp
* Description: Source file of the whole-program case nc_cpp_union_defined_in_one_unit.
********************************************************************************
*/

#include "handle.hpp"

namespace corpus
{
    union Handle //@ R407
    {
        std::int32_t integer;
        float        real;
    };

    std::int32_t handle_read(const union Handle* value)
    {
        return value->integer;
    }
} // namespace corpus
