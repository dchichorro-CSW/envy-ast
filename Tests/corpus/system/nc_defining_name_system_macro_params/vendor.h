/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: vendor.h
* Description: Header of the whole-program case nc_defining_name_system_macro_params.
********************************************************************************
*/

/* A vendor header: '#pragma GCC system_header' makes it a system header, as an -isystem
   path would. These macros take the name of a parameter, or of a local, from their caller. */
#ifndef VENDOR_H
#define VENDOR_H

#pragma GCC system_header

#include <stdint.h>

#define VENDOR_PROTOTYPE_NAMED(fn, param) int32_t fn(int32_t param)
#define VENDOR_CALLBACK_NAMED(name, param) typedef int32_t (*name)(void* param)
#define VENDOR_DOUBLE_NAMED(local, out) \
    do \
    { \
        int32_t local = (out); \
        (out)         = local * 2; \
    } while (0)

#endif
