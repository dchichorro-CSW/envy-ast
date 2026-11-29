/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_member_counter.c
* Description: Compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 compliant (Rule 14.2): a structure member as the loop counter, and an array element
   in the same place; the body reads the counter and never writes it. */
#include <stdint.h>

struct ring
{
    uint16_t pos;
    uint16_t cell[ 8 ];
};

static void clear(struct ring *r, uint32_t slot[ 2 ], uint32_t n);
static void clear(struct ring *r, uint32_t slot[ 2 ], uint32_t n)
{
    for (r->pos = 0U; r->pos < 8U; ++( r->pos ))
    {
        r->cell[ r->pos ] = 0U;
    }

    for (slot[ 0 ] = 0U; slot[ 0 ] < n; slot[ 0 ]++)
    {
        slot[ 1 ] = slot[ 0 ];
    }
}
