/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_invariant_enum_boolean_tagged.c
* Description: Compliant case for MISRA C:2025 Rules 14.3, 14.4 and 10.3 (R029, R030, R098).
********************************************************************************
*/

//@boolean-type bool_t
/* R029/R030/R098 compliant: the same Boolean enumeration with a tag, the typedef written in
   the same declaration. That declaration is what defines the Boolean type, so the
   enumeration's constants are the type's true and false (Appendix D.6.2) whichever of the
   two spellings declares it (c_invariant_enum_boolean). */
#include <stdint.h>

typedef enum bool_tag
{
    B_FALSE = 0,
    B_TRUE  = 1
} bool_t;

static bool_t armed = B_FALSE;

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
    armed = B_TRUE;
    if (armed)
    {
        r = r + 2U;
    }

    return r;
}
