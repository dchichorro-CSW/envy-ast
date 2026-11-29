/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cpp_pp_header_scope.hpp
* Description: Companion header of nc_cpp_pp_header_scope.cpp.
********************************************************************************
*/

// Companion header for nc_cpp_pp_header_scope.cpp.
#ifndef NC_CPP_PP_HEADER_SCOPE_HPP
#define NC_CPP_PP_HEADER_SCOPE_HPP

#include <cstdint>

namespace corpus
{
    using scope_count_t = std::int32_t;
}

#include <cstddef>                                      //@ R437

/* A C-style comment holding a second /* opener */      //@ R315
// A line comment that swallows the line below      //@ R317 \
   because it ends in a backslash
// A trigraph's characters: ??=                         //@ R314

#define SCOPE_JOIN(a, b) a ## b                         //@ R445
#define SCOPE_TEXT(x) #x ## _text                       //@ R445 R446
#define SCOPE_PICK(a, b) ((a) + (b))

#if SCOPE_UNSET                                         //@ R441
#endif

#if 0
#elsif SCOPE_TYPO                                       //@ R435
#endif

namespace corpus
{
    inline std::int32_t scope_pick(std::int32_t value)
    {
        return SCOPE_PICK(value,
#ifdef SCOPE_UNSET                                      //@ R449
                          1
#else
                          2
#endif
        );
    }
} // namespace corpus

#endif
