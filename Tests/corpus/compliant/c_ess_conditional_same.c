/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ess_conditional_same.c
* Description: Compliant case for MISRA C:2025 Rule 10.4 (R099).
********************************************************************************
*/

/* R099 (10.4) compliant: the second and third operands of ?: in one essential type
   category -- the same named enumeration, both Boolean, both unsigned of different
   widths, both characters -- and a real with a complex floating operand, which
   exception 3 permits for the conditional as for the arithmetic operators. MISRA's own
   compliant `cf32a += f32a` is reported no longer either. */
#include <complex.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum colour
{
    RED,
    GREEN
};

static float _Complex g_complex;

static int32_t same_category(bool flag, uint8_t u8a, uint32_t u32a, char cha, float f32a,
                             float _Complex cf32a, const int32_t* p)
{
    uint32_t       widths = flag ? u8a : u32a;
    enum colour    shade  = flag ? RED : GREEN;
    bool           truth  = flag ? true : false;
    char           letter = flag ? cha : 'x';
    float _Complex mixed  = flag ? f32a : cf32a;
    const int32_t* chosen = flag ? p : NULL;
    float _Complex sum    = cf32a;

    sum += f32a;

    return ( int32_t ) widths + ( int32_t ) shade + ( truth ? 1 : 0 ) + ( int32_t ) letter +
           ( ( chosen == NULL ) ? 0 : 1 ) + ( ( mixed == sum ) ? 1 : 0 );
}

static int32_t use(void);
static int32_t use(void)
{
    return same_category(true, 1U, 2U, 'a', 1.0F, g_complex, NULL);
}
