/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: defs.h
* Description: Header of the whole-program case c_defining_name_other_kinds.
********************************************************************************
*/

/* The interface of defs.c, and a function the program declares and never defines --
   a name that defines nothing, which the rules do not ask about. */
#ifndef C_DEFINING_NAME_OTHER_KINDS_DEFS_H
#define C_DEFINING_NAME_OTHER_KINDS_DEFS_H

#include <stdint.h>

extern int32_t g_total;

extern int32_t defs_total(void);
extern int32_t defs_local(void);

extern int32_t other_total(void);

extern int32_t only_declared(int32_t value);

#endif
