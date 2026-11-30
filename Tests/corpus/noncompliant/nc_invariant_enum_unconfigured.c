/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_invariant_enum_unconfigured.c
* Description: Non-compliant case for MISRA C:2025 Rules 14.3 and 14.4 (R029, R030).
********************************************************************************
*/

/* R029/R030 non-compliant (Rules 14.3 and 14.4): a Boolean enumeration the analyser has not
   been told is Boolean. Without that, B_TRUE and B_FALSE are constants of an enumeration of
   their own (Appendix D.5), so neither is the true or the false of C:2025's exceptions, and
   neither is a Boolean condition. Naming the typedef as the Boolean type makes the same
   loops compliant (c_invariant_enum_boolean). */
#include <stdint.h>

typedef enum
{
    B_FALSE = 0,
    B_TRUE  = 1
} bool_t;

static uint32_t loops(volatile const uint32_t *flag);
static uint32_t loops(volatile const uint32_t *flag)
{
    uint32_t r = 0U;

    while (B_TRUE)                     //@ R029 R030
    {
        if (*flag != 0U)
        {
            break;
        }
    }
    do                                 //@ R029 R030
    {
        r = r + 1U;
    } while (B_FALSE);
    if (B_TRUE)                        //@ R029 R030
    {
        r = r + 2U;
    }

    return r;
}
