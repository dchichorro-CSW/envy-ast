/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: defs.h
* Description: Header of the whole-program case c_defining_name_prototype_nolinkage.
********************************************************************************
*/

/* The interface of defs.c, and prototypes and a function type whose parameters take names
   that something in the program also uses -- a block-scope static, a local, a member -- none
   of which has linkage. Rules 5.8 and 5.9 compare a parameter of a prototype or of a
   function type since 2026-10-18, and only against a name that defines an object or function
   with linkage, so none of these is reported. */
#ifndef C_DEFINING_NAME_PROTOTYPE_NOLINKAGE_DEFS_H
#define C_DEFINING_NAME_PROTOTYPE_NOLINKAGE_DEFS_H

#include <stdint.h>

struct extent
{
    int32_t width;
    int32_t height;
};

typedef int32_t (*measure_t)(int32_t width, int32_t calls);

extern int32_t g_rate;
extern int32_t g_limit;

extern int32_t defs_area(const struct extent* shape);
extern int32_t defs_count(void);
extern int32_t defs_scaled(int32_t index, int32_t calls);
extern int32_t user_total(void);

#endif
