/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_lit_in_condition.c
* Description: Non-compliant case for MISRA C:2025 Rules 7.1, 7.2 and 7.3 (R076, R077, R078).
********************************************************************************
*/

/* R076 R077 R078 non-compliant: constants of a controlling expression.

   A constant written into #if or #elif is a constant of the program, and Rule 7.2's
   amplification names the directives outright, but none of it reaches a syntax tree,
   so chapter 7's detectors never saw one until 2026-10-16. Three of these are written
   in a macro that only a directive expands, and are reported where they are written.
   In a directive every constant is of intmax_t or uintmax_t, so the unsigned ones
   without a suffix are those too large for intmax_t. */
#include <stdint.h>

#define LC_VERSION 5l                                   //@ R078
#define LC_MODE    010                                  //@ R076
#define LC_LARGE   0xFFFFFFFFFFFFFFFE                   //@ R077

#if LC_VERSION > 3L
#endif

#if LC_MODE == 8
#endif

#if LC_LARGE > 1U
#endif

#if 2l > 1                                              //@ R078
#endif

#if 010 == 8                                            //@ R076
#endif

#if 0xFFFFFFFFFFFFFFFF > 1                              //@ R077
#endif

#if 0x8000000000000000 > 1                              //@ R077
#endif

#if 0
#elif 017 > 1                                           //@ R076
#endif

#if 0
#elif 4lu > 1                                           //@ R078
#endif

static int32_t in_condition(void);
static int32_t in_condition(void)
{
    return 0;
}
