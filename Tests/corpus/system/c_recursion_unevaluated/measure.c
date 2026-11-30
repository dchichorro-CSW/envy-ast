/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: measure.c
* Description: Source file of the whole-program case c_recursion_unevaluated.
********************************************************************************
*/

/* R016 compliant (Rule 17.2): a call in the operand of sizeof, or in an association a
   generic selection does not choose, is never made -- so neither the function naming itself
   there nor the pair naming each other there recurses. Rule 13.6 has its own finding for
   the first. */
#include <stdint.h>

static uint32_t measure_a(uint32_t n);
static uint32_t measure_b(uint32_t n);
static uint32_t measure_a(uint32_t n)
{
    return (uint32_t)sizeof(measure_b(n));    //@ R121
}
static uint32_t measure_b(uint32_t n)
{
    return measure_a(n) + 1U;
}

uint32_t measure_entry(uint32_t n);           //@ R088
uint32_t measure_entry(uint32_t n)
{
    return measure_b(n);
}
