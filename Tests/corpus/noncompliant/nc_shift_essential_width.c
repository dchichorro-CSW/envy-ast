/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_shift_essential_width.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.2 (R044).
********************************************************************************
*/

/* R044 (12.2) non-compliant: a shift amount not below the width of the left operand's
   ESSENTIAL type, which is what the rule names. `1u << 9u` is the shape of the rule's own
   example: one is eight bits wide. A sum of two uint8_t is still eight bits, a four-bit
   field is eight, and a constant whose value needs sixteen bits is sixteen. Until
   2026-10-16 the C type of the operand was read, which saw a narrow OBJECT and none of
   these. */
#include <stdint.h>

struct flags
{
    uint32_t low : 4;
};

static uint32_t shifts(uint8_t a, uint8_t b, struct flags f);
static uint32_t shifts(uint8_t a, uint8_t b, struct flags f)
{
    uint32_t r = 0U;

    r += 1u << 9u;                                  //@ R044
    r += ( uint32_t )( ( a + b ) << 8U );           //@ R044 R103
    r += f.low << 8U;                               //@ R044 R102
    r += 0xFFU << 8U;                               //@ R044
    r += 1U << 31U;                                 //@ R044

    return r;
}

static uint32_t use(void);
static uint32_t use(void)
{
    const struct flags f = { 3U };

    return shifts(1U, 2U, f);
}
