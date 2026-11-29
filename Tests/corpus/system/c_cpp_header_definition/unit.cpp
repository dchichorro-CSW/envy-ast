/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: unit.cpp
* Description: Source file of the whole-program case c_cpp_header_definition.
********************************************************************************
*/

#include "defs.hpp"

namespace corpus
{
    void declared_only()
    {
    }

    std::int32_t use_them()
    {
        declared_only();
        implemented_inline();

        Gauge gauge{ limit };
        gauge.reset();

        return gauge.doubled();
    }
} // namespace corpus
