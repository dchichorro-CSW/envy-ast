/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case c_cpp_odr_units_internal.
********************************************************************************
*/

#include "shared.hpp"

namespace corpus
{
    std::int64_t use_one()
    {
        const Stride stride{ 2 };

        return widen(stride.amount) + step_size() + stretch(stride) + local_bytes();
    }
} // namespace corpus
