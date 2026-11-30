/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_lit_pasted.c
* Description: Non-compliant case for MISRA C:2025 Rules 7.1 and 7.3 (R076, R078).
********************************************************************************
*/

/* R076 R078 non-compliant: constants formed by the token-pasting operator.

   A pasted literal was written nowhere -- its spelling lives in the preprocessor's
   scratch buffer, which is not a file -- so until 2026-10-16 every finding about one was
   dropped. It is reported where the macro that formed it is invoked, the line that has
   to change. */
#include <stdint.h>

#define LP_UNSIGNED(x) x ## U                           //@ R144
#define LP_LONG(x)     x ## L                           //@ R144
#define LP_LOWER(x)    x ## l                           //@ R144
#define LP_JOIN(a, b)  a ## b                           //@ R144

static uint32_t pasted(void);
static uint32_t pasted(void)
{
    const uint32_t octal  = LP_UNSIGNED(012);           //@ R076
    const int64_t  lower  = LP_LOWER(5);                //@ R078
    const int32_t  joined = LP_JOIN(0, 17);             //@ R076
    const int64_t  upper  = LP_LONG(6);
    const int64_t  long_8 = LP_LONG(017);               //@ R076
    const int64_t  glued  = LP_JOIN(5, l);              //@ R078
    const uint64_t both   = LP_JOIN(7, lu);             //@ R078

    return octal + (uint32_t)lower + (uint32_t)joined + (uint32_t)upper +
           (uint32_t)long_8 + (uint32_t)glued + (uint32_t)both;
}
