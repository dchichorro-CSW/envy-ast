/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_variable_length_sizeof.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.8 (R129).
********************************************************************************
*/

/* R129 (18.8) non-compliant: a variable-length array type named as the operand of
   sizeof or _Alignof. The rule is about the type, and a type name in sizeof uses it as
   plainly as a declaration does -- its size is then worked out while the program runs.
   A typedef of such a type is reported where it is declared, and naming it in sizeof is
   another use. Until 2026-10-16 only declarations were asked. */
#include <stddef.h>
#include <stdint.h>

static size_t row_bytes(int32_t n);
static size_t row_bytes(int32_t n)
{
    return sizeof(int32_t[n]);               //@ R129
}

static size_t grid_bytes(int32_t n);
static size_t grid_bytes(int32_t n)
{
    return sizeof(int32_t[2][n]);            //@ R129
}

static size_t named_row_bytes(int32_t n);
static size_t named_row_bytes(int32_t n)
{
    typedef int32_t row_t[n];                //@ R129

    return sizeof(row_t);                    //@ R129
}

static size_t row_alignment(int32_t n);
static size_t row_alignment(int32_t n)
{
    return _Alignof(int32_t[n]);             //@ R129
}
