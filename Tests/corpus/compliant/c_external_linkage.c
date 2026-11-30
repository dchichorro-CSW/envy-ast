/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_external_linkage.c
* Description: Compliant case for MISRA C:2025 Rule 8.8 (R036).
********************************************************************************
*/

/* R036 compliant: 'shared' has external linkage, so 8.8 does not apply — a
   non-static declaration of an external object is correct. */
#include "c_external_linkage.h"

int shared = 5;   //@ R207

static int total(void);   //@ R207
static int total(void)   //@ R207
{
    return shared;
}
