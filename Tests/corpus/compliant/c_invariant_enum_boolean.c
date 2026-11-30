/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_invariant_enum_boolean.c
* Description: Compliant case for MISRA C:2025 Rules 14.3, 14.4 and 10.3 (R029, R030, R098).
********************************************************************************
*/

//@boolean-type bool_t
/* R029/R030/R098 compliant: a project whose Boolean type is an enumeration, and which has
   told the analyser so. Appendix D.6.2 gives the constants of an enumeration that defines
   an essentially Boolean type that type too, so B_TRUE and B_FALSE are the true and false
   C:2025's Rule 14.3 exceptions name, a Boolean condition for Rule 14.4, and the right value
   to store in such an object for Rule 10.3. Until 2026-10-17 the constants kept the
   enumeration's own essential type while objects of the typedef were already Boolean, and
   every line below was a finding. */
#include <stdint.h>

typedef enum
{
    B_FALSE = 0,
    B_TRUE  = 1
} bool_t;

static bool_t ready = B_FALSE;

static uint32_t loops(volatile const uint32_t *flag);
static uint32_t loops(volatile const uint32_t *flag)
{
    uint32_t r = 0U;

    while (B_TRUE)
    {
        if (*flag != 0U)
        {
            break;
        }
    }
    do
    {
        r = r + 1U;
    } while (B_FALSE);
    ready = B_TRUE;
    if (ready)
    {
        r = r + 2U;
    }

    return r;
}
