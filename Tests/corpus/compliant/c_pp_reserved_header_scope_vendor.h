/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_reserved_header_scope_vendor.h
* Description: Header included by c_pp_reserved_header_scope.c.
********************************************************************************
*/

/* A vendor's header, made a system header the way a compiler's search path would make
   it -- everything after the pragma is the implementation's. */
#ifndef C_PP_RESERVED_HEADER_SCOPE_VENDOR_H
#define C_PP_RESERVED_HEADER_SCOPE_VENDOR_H

#pragma GCC system_header

#define _VENDOR_SCOPE_RESERVED 1
#undef _VENDOR_SCOPE_RESERVED
#define __VENDOR_SCOPE_DOUBLE 2
#define VENDOR_SCOPE_VALUE 3U

#endif
