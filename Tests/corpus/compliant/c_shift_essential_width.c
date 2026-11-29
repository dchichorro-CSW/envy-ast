/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_shift_essential_width.c
* Description: Compliant case for MISRA C:2025 Rule 12.2 (R044).
********************************************************************************
*/

/* R044 (12.2) compliant: every shift amount below the width of the left operand's
   ESSENTIAL type. A constant cast or suffixed to a wider type, a composite cast before it
   is shifted, and a constant whose own value already needs the width are all in range --
   the cast and the suffix being the two remedies the rule's own examples use. */
#include <stdint.h>

struct flags
{
    uint32_t low : 4;
};

static uint32_t shifts(uint8_t a, uint8_t b, struct flags f);
static uint32_t shifts(uint8_t a, uint8_t b, struct flags f)
{
    uint32_t r = 0U;

    r += ( uint32_t )( ( uint16_t ) 1u << 9u );
    r += ( uint32_t )( 1UL << 12u );
    r += ( uint32_t ) a << 8U;
    r += ( uint32_t ) b << 8U;
    r += 0x100U << 4U;
    r += ( uint32_t ) f.low << 8U;
    r += 0x40000000U << 1U;

    return r;
}

static uint32_t use(void);
static uint32_t use(void)
{
    const struct flags f = { 3U };

    return shifts(1U, 2U, f);
}
