/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_eval_order_distinct_elements.c
* Description: Compliant case for MISRA C:2025 Rule 13.2 (R117).
********************************************************************************
*/

/* R117 compliant (Rule 13.2): elements at two different constant subscripts, or at
   subscripts that are not the same object, are not compared as one object. */
#include <stdint.h>

static void distinct(uint32_t arr[ 4 ], uint32_t *p, const uint32_t *q, uint32_t i,
                     uint32_t j);
static void distinct(uint32_t arr[ 4 ], uint32_t *p, const uint32_t *q, uint32_t i,
                     uint32_t j)
{
    arr[ 0 ] = arr[ 1 ]++;           //@ R118
    arr[ i ] = arr[ j ];
    p[ i ] = q[ i ];
}
