/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_invariant_boolean_casts.c
* Description: Compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

//@boolean-type bool_t
/* R029 compliant (Rule 14.3): the Boolean true and false of a project without <stdbool.h>.
   Appendix D.6.4 says such a project writes a Boolean constant as an explicit cast to a
   Boolean type, so a cast of 1 or 0 to _Bool, or to the typedef the analyser is told is
   Boolean, is the 'true' or 'false' of C:2025's exceptions -- spelled bare or through a
   macro, as a project's TRUE and FALSE usually are. */
#include <stdint.h>

typedef uint8_t bool_t;

#define TRUE  ((bool_t)1U)
#define FALSE ((bool_t)0U)

static uint32_t loops(volatile const uint32_t *flag);
static uint32_t loops(volatile const uint32_t *flag)
{
    uint32_t r = 0U;

    while (TRUE)
    {
        if (*flag != 0U)
        {
            break;
        }
    }
    while ((_Bool)1)
    {
        if (*flag != 0U)
        {
            break;
        }
    }
    do
    {
        r = r + 1U;
    } while (FALSE);
    do
    {
        r = r + 2U;
    } while ((bool_t)0);

    return r;
}
