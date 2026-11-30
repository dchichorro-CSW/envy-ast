/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_recursion_sizeof_operand.c
* Description: Compliant case for MISRA C:2025 Rule 17.2 (R016).
********************************************************************************
*/

/* R016 compliant (Rule 17.2): a call in the operand of sizeof is never made, so a function
   naming itself there does not call itself. It was reported as recursion until 2026-10-17.
   Rule 13.6 reports the call in the operand, which is its own question. */
#include <stdint.h>

static uint32_t width_of(uint32_t n);
static uint32_t width_of(uint32_t n)
{
    return (uint32_t)sizeof(width_of(n));   //@ R121
}

static uint32_t user(void);
static uint32_t user(void)
{
    return width_of(1U);
}
