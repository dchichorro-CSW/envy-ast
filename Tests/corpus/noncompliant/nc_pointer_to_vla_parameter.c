/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pointer_to_vla_parameter.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.10 (R131).
********************************************************************************
*/

/* R131 (18.10) non-compliant: pointers to a variable-length array that are not written
   as pointers. A parameter declared as an array of arrays is rewritten to a pointer to
   its element, so 'uint16_t a[ n ][ n ]' and 'uint16_t a[ 4 ][ n ]' are pointers to
   'uint16_t[ n ]' -- the amplification says an array of arrays is a pointer-to-array
   parameter. And an array of pointers to a variable-length array declares such
   pointers. Each of these also names a variable-length array type, which R129 reports
   on its own account; R131 was silent on all of them until 2026-10-16. */
#include <stdint.h>

static void square(uint16_t n, uint16_t a[n][n]);        //@ R129 R131
static void square(uint16_t n, uint16_t a[n][n])         //@ R129 R131
{
    a[0][0] = n;
}

static void rows_of(uint16_t n, uint16_t a[4][n]);       //@ R129 R131
static void rows_of(uint16_t n, uint16_t a[4][n])        //@ R129 R131
{
    a[3][0] = n;
}

static uint16_t table_of_rows(uint16_t n, uint16_t (*first)[n]); //@ R131
static uint16_t table_of_rows(uint16_t n, uint16_t (*first)[n])  //@ R131
{
    uint16_t (*rows[2])[n];                                       //@ R131

    rows[0] = first;
    rows[1] = first;

    return (*rows[1])[0];
}
