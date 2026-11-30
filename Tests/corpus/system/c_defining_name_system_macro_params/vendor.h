/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: vendor.h
* Description: Header of the whole-program case c_defining_name_system_macro_params.
********************************************************************************
*/

/* A vendor header: '#pragma GCC system_header' makes it a system header, as an -isystem
   path would. Its macros write declarations whose parameters, and a local, it names
   itself. */
#ifndef VENDOR_H
#define VENDOR_H

#pragma GCC system_header

#include <stdint.h>

#define VENDOR_CALLBACK(name) typedef int32_t (*name)(int32_t count, void* data)
#define VENDOR_PROTOTYPE(fn) int32_t fn(int32_t count, void* data)
#define VENDOR_HANDLER(fn) \
    static int32_t fn(int32_t count) \
    { \
        return count; \
    }
#define VENDOR_DOUBLE(out) \
    do \
    { \
        int32_t count = (out); \
        (out)         = count * 2; \
    } while (0)

#endif
