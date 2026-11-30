/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_invariant_permitted_loops.c
* Description: Compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

//@boolean-type bool_t
/* R029 compliant (Rule 14.3): the four invariant loops C:2025 permits, spelled with true and
   false, with 1 and 0, and with a C99 project's own Boolean true written as a cast of 1 to
   the type the analyser is told is Boolean (Appendix D.6.4). A cast of 1 to any other type
   is not the literal (nc_invariant_loop_casts). */
#include <stdbool.h>
#include <stdint.h>

typedef uint8_t bool_t;
#define TRUE ( ( bool_t ) 1 )

static uint32_t loops(volatile const uint32_t *flag);
static uint32_t loops(volatile const uint32_t *flag)
{
    uint32_t r = 0U;

    for (;;)
    {
        if (*flag != 0U)
        {
            break;
        }
    }
    while (true)
    {
        break;
    }
    while (1)                          //@ R030
    {
        break;
    }
    while (TRUE)
    {
        break;
    }
    do                                 //@ R030
    {
        r = r + 1U;
    } while (0);
    do
    {
        r = r + 2U;
    } while (false);

    return r;
}
