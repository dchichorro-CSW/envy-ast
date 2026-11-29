/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_invariant_loop_forms.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/* R029 non-compliant (Rule 14.3): MISRA C:2025 permits exactly four invariant loops -- for
   (;; ), while ( true ), do ... while ( true) and do ... while ( false ), with 1 and 0 for
   true and false. A loop whose condition only folds to one of those values is not among them;
   MISRA's own example marks 'do ... while ( 0u == 1u )'. */
#include <stdint.h>

static uint32_t loops(uint32_t n);
static uint32_t loops(uint32_t n)
{
    uint32_t r = 0U;

    while (1U == 1U)                   //@ R029
    {
        break;
    }

    do                                 //@ R029
    {
        r = r + 1U;
    } while (0U == 1U);

    while (2)                          //@ R029 R030
    {
        break;
    }

    for (; 1; )                        //@ R029 R028 R030
    {
        r = r + n;
        break;
    }

    return r;
}
