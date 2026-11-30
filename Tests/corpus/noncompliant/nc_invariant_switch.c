/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_invariant_switch.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/* R029 non-compliant (Rule 14.3): the rule's amplification names the controlling
   expression of a switch, and one whose value is fixed selects one clause for good. */
#include <stdint.h>

#define MODE 2U

static uint32_t pick(void);
static uint32_t pick(void)
{
    uint32_t r;

    switch (MODE)                      //@ R029
    {
        case 1U:
            r = 1U;
            break;
        default:
            r = 0U;
            break;
    }

    switch (sizeof(uint32_t))          //@ R029
    {
        case 4U:
            r = r + 4U;
            break;
        default:
            break;
    }

    switch (3U)                        //@ R029
    {
        case 3U:
            r = r + 3U;
            break;
        default:
            break;
    }

    return r;
}
