/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_shadow_project_macro.h
* Description: Companion header of nc_shadow_project_macro.c.
********************************************************************************
*/

/* A header of the project's own: its macros are the project's writing, as the same text
   in a system header is the library's (c_shadow_system_macro). */
#ifndef NC_SHADOW_PROJECT_MACRO_H
#define NC_SHADOW_PROJECT_MACRO_H

#include <stdbool.h>
#include <stdint.h>

#define PROJECT_HANDLER(fn) \
    static int32_t fn(int32_t count); \
    static int32_t fn(int32_t count) \
    { \
        return count + 1; \
    }

#define PROJECT_TWICE(out) \
    do \
    { \
        int32_t index = (out); \
        (out)         = index * 2; \
    } while (false)

#endif
