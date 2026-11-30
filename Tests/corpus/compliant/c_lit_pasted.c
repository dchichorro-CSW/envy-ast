/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_lit_pasted.c
* Description: Compliant case for MISRA C:2025 Rules 7.1 and 7.3 (R076, R078).
********************************************************************************
*/

/* R076 R078 compliant: pasted constants whose form is the project's to choose and is
   right, and two whose suspect part a standard header's own macro supplied.

   A suffix or a leading zero that the library's macro pastes onto the project's digits
   is the library's doing, as the rest of a standard header's macros are. */
#include <stdint.h>
#include "c_lit_pasted.h"

#define LP_HEX(x)      0x ## x                          //@ R144
#define LP_UNSIGNED(x) x ## U                           //@ R144

static uint32_t pasted(void);
static uint32_t pasted(void)
{
    const uint32_t hexadecimal = LP_HEX(10U);
    const uint32_t decimal     = LP_UNSIGNED(12);
    const int64_t  library     = LPS_LONG(5);
    const int32_t  zero_first  = LPS_LEADING_ZERO(17);

    return hexadecimal + decimal + (uint32_t)library + (uint32_t)zero_first;
}
