/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: use.c
* Description: Source file of the whole-program case c_type_used_in_macro.
********************************************************************************
*/

/* This unit expands neither accessor. Nothing here may be reported: both the type and
   the tag are named by macros the header defines. */
#include "regs.h"

static int untouched(void);   //@ R207

static int untouched(void)   //@ R207
{
    return 0;
}
