/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: main.cpp
* Description: Source file of the whole-program case nc_cpp_unnecessary_write_unused_local.
********************************************************************************
*/

/* R302 (C++ 0.1.1) beside R304 (C++ 0.2.1). A local named nowhere after its declaration
   is an unused variable, Rule 0.2.1's subject, which R304 reports; its initialization is
   not reported again under Rule 0.1.1. The guideline's own example marks the same line
   under Rule 0.1.1; the finding a reader gets is one, and it names the defect in the
   narrower terms. A local that is named, only ever written, is this rule's. */
#include <cstdint>

namespace corpus
{
    std::int32_t copied_and_dropped(std::int32_t given) //@ R337
    {
        auto copy_never_named = given; //@ R304
        return 0;
    }

    std::int32_t written_and_dropped(std::int32_t given) //@ R337
    {
        std::int32_t written_only = given;
        written_only = 2; //@ R302 R302
        return 0;
    }
} // namespace corpus
