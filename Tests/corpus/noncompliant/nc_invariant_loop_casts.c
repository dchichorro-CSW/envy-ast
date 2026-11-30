/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_invariant_loop_casts.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/* R029 non-compliant (Rule 14.3): an invariant loop condition written as a cast of 1 or 0 to a
   type that is not the Boolean one. C:2025's exceptions name 'true' and 'false' and let the
   literals 1 and 0 stand in for them; a cast to an integer, a floating or a character type
   is neither, and nor is a cast to a project typedef the analyser has not been told is
   Boolean. Until 2026-10-17 every cast of the literal was passed over, whatever its type. */
#include <stdint.h>

typedef uint8_t bool_t;
typedef float   float32_t;

static uint32_t loops(volatile const uint32_t *flag);
static uint32_t loops(volatile const uint32_t *flag)
{
    uint32_t r = 0U;

    while ((int32_t)1)                 //@ R029 R030
    {
        if (*flag != 0U)
        {
            break;
        }
    }
    while ((float32_t)1)               //@ R029 R030
    {
        if (*flag != 0U)
        {
            break;
        }
    }
    while ((bool_t)1)                  //@ R029 R030
    {
        if (*flag != 0U)
        {
            break;
        }
    }
    do                                 //@ R029 R030
    {
        r = r + 1U;
    } while ((uint8_t)0);
    do                                 //@ R029 R030
    {
        r = r + 2U;
    } while ((char)0);

    return r;
}
