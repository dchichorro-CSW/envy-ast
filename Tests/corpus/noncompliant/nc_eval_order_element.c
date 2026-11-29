/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_eval_order_element.c
* Description: Non-compliant case for MISRA C:2025 Rule 13.2 (R117).
********************************************************************************
*/

/* R117 non-compliant (Rule 13.2): an array element modified twice, and a member read in the
   subscript of an element whose store also modifies it. Both are undefined in C. */
#include <stdint.h>

struct ring_t
{
    uint32_t n;
    uint32_t buf[ 4 ];
};

static void elements(uint32_t arr[ 4 ], uint32_t *p, uint32_t k, struct ring_t r);
static void elements(uint32_t arr[ 4 ], uint32_t *p, uint32_t k, struct ring_t r)
{
    arr[ 0 ] = arr[ 0 ]++;           //@ R117 R118
    p[ k ] = p[ k ]++;               //@ R117 R118
    r.buf[ r.n ] = r.n++;            //@ R117 R118
    (void)r;
}
