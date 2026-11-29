/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_sizeof_array_param.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.5 (R043).
********************************************************************************
*/

/* R043 non-compliant: sizeof of a parameter declared as an array — it is really a
   pointer, so this measures a pointer, not the array. */

#include <stddef.h>
static size_t count_elements(int a[4]);
static size_t count_elements(int a[4])   //@ R086
{
    return sizeof(a) / sizeof(int);   //@ R043
}
