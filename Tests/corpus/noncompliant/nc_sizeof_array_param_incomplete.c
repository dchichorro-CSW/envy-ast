/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_sizeof_array_param_incomplete.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.5 (R043).
********************************************************************************
*/

/* R043 non-compliant: an unsized array parameter is also adjusted to a pointer. */

#include <stddef.h>
static size_t length_of(char buf[]);
static size_t length_of(char buf[])   //@ R086
{
    return sizeof(buf);   //@ R043
}
