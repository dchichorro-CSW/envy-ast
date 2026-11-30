/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_lit_in_condition.c
* Description: Compliant case for MISRA C:2025 Rules 7.1, 7.2 and 7.3 (R076, R077, R078).
********************************************************************************
*/

/* R076 R077 R078 compliant: the constants of controlling expressions written as chapter
   7 asks, and two the rules do not reach because the directive is never evaluated -- an
   #elif after a branch already taken, and a directive inside excluded code.

   In a directive every constant is of intmax_t or uintmax_t, so a hexadecimal constant
   that fits intmax_t is signed there and needs no suffix. */
#include <stdint.h>

#define LC_LIMIT 5L

#if LC_LIMIT > 3L
#endif

#if 0x7FFFFFFFFFFFFFFF > 1
#endif

#if 0xFFFFFFFFFFFFFFFFU > 1U
#endif

#if 1
#elif 010 > 4l
#endif

#if 0
#if 010 > 4l
#endif
#endif

static int32_t in_condition(void);
static int32_t in_condition(void)
{
    return 0;
}
