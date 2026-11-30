/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_header_scope_vendor.h
* Description: Header included by c_pp_header_scope.c.
********************************************************************************
*/

/* A vendor's header, made a system header the way a compiler's search path would make
   it -- everything after the pragma is the implementation's. */
#ifndef C_PP_HEADER_SCOPE_VENDOR_H
#define C_PP_HEADER_SCOPE_VENDOR_H

#pragma GCC system_header

#include <stdint.h>

typedef int32_t vendor_count_t;

#include <stddef.h>

/* A block comment holding a second /* opener */
// A line comment that swallows the line below \
   because it ends in a backslash

/* A trigraph in a comment: ??= */

#define inline __inline
#define _VENDOR_RESERVED 1
#undef VENDOR_NEVER_DEFINED
#define VENDOR_JOIN(a, b) a ## b
#define VENDOR_PRODUCT(a, b) ((a) * b)

#if 2
#endif

#if VENDOR_UNSET
#endif

#if 0
#elsif VENDOR_TYPO
#endif

#endif
