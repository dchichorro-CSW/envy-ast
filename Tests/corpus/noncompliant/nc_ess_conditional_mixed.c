/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ess_conditional_mixed.c
* Description: Non-compliant case for MISRA C:2025 Rule 10.4 (R099).
********************************************************************************
*/

/* R099 (10.4) non-compliant: the second and third operands of ?: in different essential
   type categories. The amplification names the two operands outright, and the comment
   on this detector said it covered them while the code asked only binary operators. */
#include <stdbool.h>
#include <stdint.h>

enum colour
{
    RED,
    GREEN
};

enum shape
{
    ROUND,
    SQUARE
};

static int32_t mixed(bool flag, uint8_t u8a, int8_t s8a, int32_t s32a, float f32a, uint32_t u32a)
{
    uint8_t  narrow = flag ? u8a : s8a;             //@ R099 R098
    float    wide   = flag ? s32a : f32a;           //@ R099
    uint32_t zeroed = flag ? u32a : 0;              //@ R099
    int32_t  shapes = ( int32_t )( flag ? RED : ROUND ); //@ R099
    int32_t  nested = flag ? ( flag ? s32a : 1 ) : f32a; //@ R099 R098

    return ( int32_t ) narrow + ( int32_t ) wide + ( int32_t ) zeroed + shapes + nested;
}

static int32_t use(void);
static int32_t use(void)
{
    return mixed(true, 1U, 1, 1, 1.0F, 1U);
}
