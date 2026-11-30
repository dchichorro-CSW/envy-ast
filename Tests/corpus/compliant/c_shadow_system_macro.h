/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_shadow_system_macro.h
* Description: Companion header of c_shadow_system_macro.c.
********************************************************************************
*/

/* A library header, made a system header the way a compiler's search path would make it.
   Its macros write a function definition and a local in a block of its own, each with a
   name the library chose. */
#ifndef C_SHADOW_SYSTEM_MACRO_H
#define C_SHADOW_SYSTEM_MACRO_H

#pragma clang system_header

#include <stdint.h>

#define LIB_HANDLER(fn) \
    static int32_t fn(int32_t count); \
    static int32_t fn(int32_t count) \
    { \
        return count + 1; \
    }

#define LIB_TWICE(out) \
    do \
    { \
        int32_t index = (out); \
        (out)         = index * 2; \
    } while (0)

#define LIB_HALVE(out) \
    do \
    { \
        int32_t count = (out); \
        (out)         = count / 2; \
    } while (0)

#endif
