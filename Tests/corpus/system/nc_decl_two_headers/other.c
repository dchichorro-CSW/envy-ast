/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: other.c
* Description: Source file of the whole-program case nc_decl_two_headers.
********************************************************************************
*/

/* A second unit that uses cfg, so the object is genuinely shared and this fixture
   reports only the Rule 8.5 defect it exists for. */
#include "opt_b.h"

int other_use(void);   //@ R088 R207

int other_use(void)   //@ R207
{
    return cfg;
}
