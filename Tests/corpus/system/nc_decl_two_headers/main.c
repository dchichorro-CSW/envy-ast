/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: main.c
* Description: Source file of the whole-program case nc_decl_two_headers.
********************************************************************************
*/

#include "opt_a.h"
#include "opt_b.h"

int cfg = 0;   //@ R207

int use(void);   //@ R088 R207

int use(void)   //@ R207
{
    return cfg;
}
