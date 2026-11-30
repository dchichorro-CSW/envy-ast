/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_const_macro_plain.c
* Description: Compliant case for MISRA C:2025 Rules 7.5 and 7.6 (R080, R081).
********************************************************************************
*/

/* R080 / R081 compliant: unsuffixed integer literals that fit the exact-width type
   the macro names, in variants at least as wide as int.

   Negating the macro rather than its argument is the form the standard shows as
   compliant — the argument itself stays a plain literal. Hexadecimal and octal
   literals are as acceptable as decimal ones. */
#include <stdint.h>

static uint32_t plain(void);
static uint32_t plain(void)
{
    return UINT32_C(10);
}

static int32_t negated(void);
static int32_t negated(void)
{
    return -INT32_C(2);
}

static uint32_t hexadecimal(void);
static uint32_t hexadecimal(void)
{
    return UINT32_C(0xFFFFFFFF);
}

static uint64_t wide(void);
static uint64_t wide(void)
{
    return UINT64_C(0x100000000);
}

static int32_t octal_form(void);
static int32_t octal_form(void)
{
    return INT32_C(0);
}
