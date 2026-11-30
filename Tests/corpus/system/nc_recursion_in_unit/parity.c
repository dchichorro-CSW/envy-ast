/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: parity.c
* Description: Source file of the whole-program case nc_recursion_in_unit.
********************************************************************************
*/

/* R016 non-compliant (Rule 17.2): recursion through other functions inside one unit -- a
   pair, and a cycle of three. Every function in a cycle is reported, at its definition. */
#include <stdint.h>

static uint32_t is_odd(uint32_t n);
static uint32_t is_even(uint32_t n);
static uint32_t is_even(uint32_t n)      //@ R016
{
    return (n == 0U) ? 1U : is_odd(n - 1U);
}
static uint32_t is_odd(uint32_t n)       //@ R016
{
    return (n == 0U) ? 0U : is_even(n - 1U);
}

static uint32_t step_c(uint32_t n);
static uint32_t step_b(uint32_t n)       //@ R016
{
    return (n == 0U) ? 0U : step_c(n - 1U);
}
static uint32_t step_a(uint32_t n)       //@ R016
{
    return (n == 0U) ? 0U : step_b(n - 1U);
}
static uint32_t step_c(uint32_t n)       //@ R016
{
    return (n == 0U) ? 0U : step_a(n - 1U);
}

uint32_t parity_entry(uint32_t n);       //@ R088
uint32_t parity_entry(uint32_t n)
{
    return is_even(n) + step_a(n);
}
