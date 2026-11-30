/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: user.cpp
* Description: Source file of the whole-program case nc_cpp_union_defined_in_one_unit.
********************************************************************************
*/

#include "handle.hpp"

namespace corpus
{
    std::int32_t handle_use(const union Handle* value)
    {
        const union Handle* copy  = value;
        const Handle*       plain = copy;

        return (plain != nullptr) ? handle_read(plain) : 0;
    }
} // namespace corpus
