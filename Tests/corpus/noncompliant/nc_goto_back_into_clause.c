/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_goto_back_into_clause.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.3 (R004).
********************************************************************************
*/

/* R004 non-compliant (Rule 15.3): a backward jump into another clause breaks Rule 15.2 and
   Rule 15.3 both; the second is the one that was not reported before 2026-10-16. */
#include <stdint.h>

static uint32_t retry(uint32_t x);
static uint32_t retry(uint32_t x)
{
    uint32_t r = 0U;

    switch (x)
    {
        case 0U:
        again:
            r = r + 1U;
            break;
        case 1U:
            if (r < 3U)
            {
                goto again;                //@ R002 R003 R004
            }
            break;
        default:
            break;
    }

    return r;
}
