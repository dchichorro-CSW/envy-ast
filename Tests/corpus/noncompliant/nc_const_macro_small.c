/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_const_macro_small.c
* Description: Non-compliant case for MISRA C:2025 Rule 7.6 (R081).
********************************************************************************
*/

/* R081 non-compliant: INT8_C, UINT8_C, INT16_C and UINT16_C. A constant built by one of them
   is narrower than int, so it is promoted to int the moment it is used — the macro does not
   give the width its name suggests, and arithmetic on it happens at int precision regardless. */
#include <stdint.h>

static int_least8_t tiny(void);
static int_least8_t tiny(void)
{
    return INT8_C(1);   //@ R081
}

static uint_least8_t tiny_unsigned(void);
static uint_least8_t tiny_unsigned(void)
{
    return UINT8_C(2);   //@ R081
}

static int_least16_t small_signed(void);
static int_least16_t small_signed(void)
{
    return INT16_C(3);   //@ R081
}

static uint_least16_t small_unsigned(void);
static uint_least16_t small_unsigned(void)
{
    return UINT16_C(4);   //@ R081
}
