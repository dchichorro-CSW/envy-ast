/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_shadow_project_macro_vendor.h
* Description: Header included by nc_shadow_project_macro.c.
********************************************************************************
*/

/* A library header, made a system header the way a compiler's search path would make it,
   whose macros take the names they declare from their caller. */
#ifndef NC_SHADOW_PROJECT_MACRO_VENDOR_H
#define NC_SHADOW_PROJECT_MACRO_VENDOR_H

#pragma clang system_header

#include <stdint.h>

#define LIB_HANDLER_NAMED(fn, param) \
    static int32_t fn(int32_t param); \
    static int32_t fn(int32_t param) \
    { \
        return param + 1; \
    }

#define LIB_TWICE_NAMED(local, out) \
    do \
    { \
        int32_t local = (out); \
        (out)         = local * 2; \
    } while (0)

#endif
