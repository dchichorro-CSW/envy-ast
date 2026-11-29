/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ppdir_include_linkage.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.1 (R135).
********************************************************************************
*/

/* R135 non-compliant: the includes of nc_ppdir_include_linkage.h follow the tokens of a
   linkage specification, written in the `#ifdef __cplusplus` arm of a header meant for
   both languages -- the idiom three ways.

   Rule 20.1 is applied to the contents of a file before preprocessing, and MISRA C
   states no exemption for a linkage specification, which C does not have: in C those
   tokens are code like any other, and every #include after them is reported. MISRA C++
   Rule 19.0.3 does exempt them, in its amplification and its example, and the C++ twin
   follows it (c_cpp_pp_header_scope.cpp). Reading the C rule the C++ way was built on
   2026-10-16 and withdrawn on review the same day, because it removes findings the
   letter of the rule asks for; the user kept the tokens counted as code on 2026-10-17,
   a compliant form existing -- the include before `extern "C"`. */
#include "nc_ppdir_include_linkage.h"

static linkage_t linkage_next(linkage_t value);
static linkage_t linkage_next(linkage_t value)
{
    return value + 1;
}
