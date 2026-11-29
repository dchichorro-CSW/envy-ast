/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_return_without_value.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

/* R018 (Rule 17.4, MANDATORY) — the guideline's second clause: a return that carries no
   expression, in a function that has a return type.

   The four fixtures that existed before this one are all the FIRST clause, where control
   runs off the end of the body. This shape is different and was silent until 2026-09-16:
   ends_in_return answered "yes, a return" to a bare `return;`, so the path counted as a
   proper one and the function never looked as though it fell through. MISRA's own example
   file for this rule gives it as non-compliant, which is how it was found.

   THIS TRANSLATION UNIT DOES NOT COMPILE, and that is the point rather than an accident.
   A valueless return in a non-void function is a constraint violation, so no conforming
   build contains one — and a static analyser is pointed at code that does not build. The
   precedent is nc_implicit_function.c, which is also a hard error and has shipped for
   months. MISRA permits no deviation against a Mandatory guideline, so going quiet here
   is the worst outcome available.

   The caller is handed whatever is in the return register, which is not something the
   function computed. */

#include <stdint.h>

static uint16_t lookup(const uint16_t table[5], uint16_t v);
static uint16_t lookup(const uint16_t table[5], uint16_t v)   //@ R018
{
    if (v >= 5U)
    {
        /* No value, on a path the caller cannot tell from a successful one. */
        return;
    }

    return table[v];
}

static int32_t use_lookup(void);
static int32_t use_lookup(void)
{
    const uint16_t table[5] = {0U, 1U, 2U, 3U, 4U};

    return (int32_t) lookup(table, 2U);
}
