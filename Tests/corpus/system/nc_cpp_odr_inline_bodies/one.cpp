/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: one.cpp
* Description: Source file of the whole-program case nc_cpp_odr_inline_bodies.
********************************************************************************
*/

#include "one.hpp"

namespace corpus
{
    std::int32_t use_one()
    {
        const Meter meter{ 2 };

        return meter.scaled() + clamp_low(-1) + detail::offset(1);
    }
} // namespace corpus
