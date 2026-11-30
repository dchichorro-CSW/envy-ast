/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: pair.h
* Description: Header of the whole-program case c_macro_declaration_in_defining_file.
********************************************************************************
*/

/* A macro that declares and defines two objects at the one place it is expanded, both
   of which another unit uses through pair_api.h. Every one of the four declarations is
   a fact of its own now: none is unused, none is referenced by one unit only, and Rule
   8.5 counts pair_api.h alone -- the macro writes the other declarations in the file
   that defines the objects. */
#ifndef PAIR_H
#define PAIR_H

#include <stdint.h>

#define DEFINE_PAIR( first, second )                                                   \
    extern int32_t first;                                                              \
    extern int32_t second;                                                             \
    int32_t        first  = 0;                                                         \
    int32_t        second = 0;

#endif
