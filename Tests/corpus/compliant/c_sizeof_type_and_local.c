/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_sizeof_type_and_local.c
* Description: Compliant case for MISRA C:2025 Rule 12.5 (R043).
********************************************************************************
*/

/* R043 compliant: sizeof of a type name, and of a local array object, both measure
   what they name — neither is a parameter declared as an array. */

#include <stddef.h>
static size_t buffer_bytes(int n);        //@ R207
static size_t buffer_bytes(int n)         //@ R207
{
    int local[16];                          //@ R207
    (void)n;
    return sizeof(int) + sizeof(local);
}
