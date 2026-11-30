/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_header_scope.h
* Description: Companion header of c_pp_header_scope.c.
********************************************************************************
*/

/* The project's own header for c_pp_header_scope.c. A URI's slashes are permitted
   inside a comment: https://example.org/misra/rule/3.1 */
#ifndef C_PP_HEADER_SCOPE_H
#define C_PP_HEADER_SCOPE_H

// A line comment may hold further // double slashes.

#include <stdint.h>
#include <stddef.h>

typedef int32_t scope_count_t;

#define SCOPE_LIMIT 4
#define SCOPE_PRODUCT(a, b) ((a) * (b))

#if defined(SCOPE_LIMIT) && (SCOPE_LIMIT > 2)
#endif

#if 0
#else
#endif

#endif
