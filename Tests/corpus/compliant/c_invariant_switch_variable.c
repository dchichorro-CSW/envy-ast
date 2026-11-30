/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_invariant_switch_variable.c
* Description: Compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/* R029 compliant (Rule 14.3): a switch on a value the program computes is not invariant. */
#include <stdint.h>

static uint32_t mode(void);
static uint32_t mode(void)
{
    return 2U;
}

static uint32_t select_mode(uint32_t state);
static uint32_t select_mode(uint32_t state)
{
    uint32_t r;

    switch (state)
    {
        case 1U:
            r = 1U;
            break;
        default:
            r = 0U;
            break;
    }

    switch (mode())
    {
        case 2U:
            r = r + 2U;
            break;
        default:
            break;
    }

    return r;
}
