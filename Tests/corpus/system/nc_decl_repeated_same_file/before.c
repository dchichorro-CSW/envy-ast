/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: before.c
* Description: Source file of the whole-program case nc_decl_repeated_same_file.
********************************************************************************
*/

/* The source file's own copy written BEFORE the header that holds the real one: the
   defining file repeats a declaration the unit already has, which order does not
   change. */
#include <stdint.h>

extern int32_t g_before;                            //@ R041 R088

#include "before.h"                                 //@ R135

int32_t g_before = 2;
