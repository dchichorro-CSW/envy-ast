/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_sizeof_pointer_param.c
* Description: Compliant case for MISRA C:2025 Rule 12.5 (R043).
********************************************************************************
*/

/* R043 compliant: a pointer parameter is not declared as an array, so sizeof of it
   (a pointer size) is exactly what is written and not flagged. */

#include <stddef.h>
static size_t pointer_size(const int *p); //@ R207
static size_t pointer_size(const int *p)  //@ R207
{
    return sizeof(p);
}
