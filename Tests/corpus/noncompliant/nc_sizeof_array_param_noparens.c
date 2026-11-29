/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_sizeof_array_param_noparens.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.5 (R043).
********************************************************************************
*/

/* R043 non-compliant: the sizeof-without-parentheses form on an array parameter. */

#include <stddef.h>
static size_t bytes_of(long items[8]);
static size_t bytes_of(long items[8])   //@ R086
{
    return sizeof items;   //@ R043 R114
}
