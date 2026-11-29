/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_extern_array_sized.c
* Description: Compliant case for MISRA C:2025 Rule 8.11 (R035).
********************************************************************************
*/

/* R035 compliant: the external array declaration states its size. */
#include "c_extern_array_sized.h"

static int first(void);   //@ R207
static int first(void)   //@ R207
{
    return lookup[0];
}
