/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_assign_argument_return.c
* Description: Compliant case for MISRA C:2025 Rules 10.3 and 10.6 (R098, R101).
********************************************************************************
*/

/* R098 (Rule 10.3) / R101 (Rule 10.6) — the calls and returns that must stay silent, and
   the three contexts where there is no destination type to compare against at all.

   The three are what keep this clause off code it has nothing to say about, and each is a
   fact about the language rather than a convenience. A call through a POINTER names no
   parameters. An argument beyond the declared parameters went through an ELLIPSIS, where
   the language declares no type and performs only the default promotions — Rule 17.1 has
   that construct and this rule does not. And a function returning VOID has no essential
   type, so the model declines it without being asked.

   nc_assign_argument_return.c holds the shapes that are findings. */

#include <stdarg.h> //@ R015
#include <stdint.h>

extern void take_unsigned(uint32_t value);  //@ R088
extern void take_wide(uint32_t value);      //@ R088
extern void variadic(uint32_t first, ...);  //@ R088

typedef void (*handler_t)(uint8_t value);

uint16_t widen(uint8_t narrow);             //@ R088
uint16_t widen(uint8_t narrow)
{
    /* Same category, and the destination is wider: an assignment to a wider essential
       type is what Rule 10.3 permits. */
    return narrow;
}

void nothing(uint32_t value);               //@ R088
void nothing(uint32_t value)
{
    (void) value;

    /* A void function returns no value, so there is nothing to judge. */
    return;
}

void argument_contexts(uint16_t narrow, uint32_t wide, handler_t through, uint8_t byte); //@ R088
void argument_contexts(uint16_t narrow, uint32_t wide, handler_t through, uint8_t byte)
{
    /* Same category, wider destination. */
    take_unsigned(narrow);

    /* Same category and same width. */
    take_wide(wide);

    /* Through a pointer: no parameter names a type to compare against. */
    through(byte);

    /* Past the ellipsis, where the language declares nothing. */
    variadic(wide, narrow, byte);

    nothing(wide);

    (void) widen(byte);
}
