/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pointer_to_vla_parameter.c
* Description: Compliant case for MISRA C:2025 Rule 18.10 (R131).
********************************************************************************
*/

/* R131 (18.10) compliant: array declarators that do not make a pointer to a
   variable-length array. A parameter written as an array of arrays of constant size is
   a pointer to a constant-size array once rewritten; an array of pointers to such an
   array points at nothing variable; and a one-dimensional parameter written with a
   variable size is rewritten to a pointer to its element -- the amplification's own
   compliant case -- though writing the size there is Rule 18.8's concern, which R129
   reports. */
#include <stdint.h>

static void grid(uint16_t a[4][8]);
static void grid(uint16_t a[4][8])
{
    a[3][7] = 1U;
}

static uint16_t fixed_rows(uint16_t (*first)[8]);
static uint16_t fixed_rows(uint16_t (*first)[8])
{
    uint16_t (*rows[2])[8];

    rows[0] = first;
    rows[1] = first;

    return (*rows[1])[0];
}

static void flat(uint16_t n, uint16_t a[n]);             //@ R129
static void flat(uint16_t n, uint16_t a[n])              //@ R129
{
    uint16_t* p = a;

    p[0] = n;
}
