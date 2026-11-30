/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: unit.cpp
* Description: Source file of the whole-program case nc_cpp_header_definition.
********************************************************************************
*/

#include "defs.hpp"

namespace corpus
{
    void use_them()
    {
        f1();
        f2();
        f3();
        f4(ans);
        a = ans;
        X held{ a };
        held.inside();
        held.outside();
    }
} // namespace corpus
