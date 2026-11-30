/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_falloff_void.c
* Description: Compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

/* R018 compliant: a void function may reach its end without a return. */
#include <stddef.h>

static void configure(int *p, int n);       //@ R207 R207
static void configure(int *p, int n)        //@ R207 R207
{
    if (p != NULL)
    {
        *p = n;
    }
}
