/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_eval_order_deref.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.2 (R117).
********************************************************************************
*/

/* R117 non-compliant (Rule 13.2): the object is reached through a pointer, which the rule's
   first note names -- the pointer is read twice, and the object it designates is modified
   and read, or modified twice, in one stretch with no sequence point. */
#include <stdint.h>

static uint32_t two(uint32_t x, uint32_t y);
static uint32_t two(uint32_t x, uint32_t y)
{
    return x + y;
}

static uint32_t through_pointer(uint32_t *p, uint32_t *q);
static uint32_t through_pointer(uint32_t *p, uint32_t *q)
{
    *p = ( *p )++;                   //@ R117 R118
    return two(*q, ( *q )++);        //@ R117 R118
}
