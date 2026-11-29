/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_union_keyword_use.cpp
* Description: Non-compliant case for MISRA C++:2023 Rule 12.3.1 (R407).
********************************************************************************
*/

// R407 (C++ 12.3.1) non-compliant: the union keyword written for a union this code does
// not define -- a vendor's union named with the keyword, and a union declared but never
// defined in the unit. C++ can name a union without the keyword, and that spelling is
// not reported; writing the keyword is. A union the unit defines keeps its one finding
// at the definition (c_cpp_union_keyword_use.cpp).
#include <cstdint>
#include "nc_cpp_union_keyword_use.h"

namespace corpus
{
    union Handle;                         //@ R407
    using HandleAlias = union Handle;     //@ R407

    std::int32_t vendor_size()
    {
        return static_cast<std::int32_t>(sizeof(union vendor_value)); //@ R407
    }

    std::int32_t read(const union vendor_value& v) //@ R407
    {
        return static_cast<std::int32_t>(v.integer);
    }
} // namespace corpus
