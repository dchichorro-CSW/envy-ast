/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: two.cpp
* Description: Source file of the whole-program case nc_cpp_odr_inline_bodies.
********************************************************************************
*/

#include "two.hpp"

namespace corpus
{
    std::int32_t use_two()
    {
        const Meter meter{ 2 };

        return meter.scaled() + clamp_low(-1) + detail::offset(1);
    }
} // namespace corpus
