/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cpp_pp_header_scope.hpp
* Description: Companion header of c_cpp_pp_header_scope.cpp.
********************************************************************************
*/

// Companion header for c_cpp_pp_header_scope.cpp.
// A URI's slashes are permitted in a comment: https://example.org/misra/5.7.1
#ifndef C_CPP_PP_HEADER_SCOPE_HPP
#define C_CPP_PP_HEADER_SCOPE_HPP

extern "C" {
#include <stddef.h>
}

extern "C"
{
#include <stdint.h>
}

#include <cstdint>

/* A C-style comment that opens nothing else */

#if defined(SCOPE_APPLE) && SCOPE_TARGET
#endif

#if 0
#else
#endif

namespace corpus
{
    inline std::int32_t scope_doubled(std::int32_t value)
    {
        return value + value;
    }
} // namespace corpus

#endif
