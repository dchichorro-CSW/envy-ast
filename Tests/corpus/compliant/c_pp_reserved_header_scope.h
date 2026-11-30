/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_reserved_header_scope.h
* Description: Companion header of c_pp_reserved_header_scope.c.
********************************************************************************
*/

/* Companion header for c_pp_reserved_header_scope.c: a project header, asked by Rule
   20.15, and holding nothing it reports. */
#ifndef C_PP_RESERVED_HEADER_SCOPE_H
#define C_PP_RESERVED_HEADER_SCOPE_H

#include <stdint.h>

#define HDR_NAME_OK 1U
#define HDR__INNER_UNDERSCORES 2U
#define EOF_MARKER 3U
#define BUFSIZ_FOR_LINES 4U

#if 0
#define _SKIPPED_RESERVED 5U
#undef _SKIPPED_RESERVED
#endif

#endif
