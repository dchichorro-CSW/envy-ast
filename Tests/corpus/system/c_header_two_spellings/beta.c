/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: beta.c
* Description: Source file of the whole-program case c_header_two_spellings.
********************************************************************************
*/

/* The same header, spelled so the path string differs. */
#include "sub/../sub/shared.h"

int beta_use(void);   //@ R088 R207

int beta_use(void)   //@ R207
{
    return shared_get(2);
}
