/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: defs.h
* Description: Header of the whole-program case nc_defining_name_prototype_params.
********************************************************************************
*/

/* The interface of defs.c, and a function the program declares and never defines, whose
   prototype names its parameter like an external object. */
#ifndef NC_DEFINING_NAME_PROTOTYPE_PARAMS_DEFS_H
#define NC_DEFINING_NAME_PROTOTYPE_PARAMS_DEFS_H

#include <stdint.h>

extern int32_t g_one;
extern int32_t g_two;
extern int32_t g_three;

extern int32_t defs_sum(void);
extern int32_t defs_hidden(void);

extern int32_t api_call(int32_t g_one);          //@ R070

#endif
