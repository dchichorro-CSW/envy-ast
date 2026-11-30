/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_condition_call.c
* Description: Compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 compliant (Rule 14.2): a call in the second clause is passed over -- whether it has
   a persistent side effect needs the whole program, as it does for Rules 13.1 and 13.5 --
   and a second clause that only reads is what the rule asks for. */
#include <stdint.h>

static uint32_t limit(void);
static uint32_t limit(void)
{
    return 8U;
}

static uint32_t count(const uint32_t *values, uint32_t n);
static uint32_t count(const uint32_t *values, uint32_t n)
{
    uint32_t i;
    uint32_t total = 0U;

    for (i = 0U; i < limit(); i++)
    {
        total = total + 1U;
    }

    for (i = 0U; (i < n) && (values[ i ] != 0U); i++)
    {
        total = total + values[ i ];
    }

    return total;
}
