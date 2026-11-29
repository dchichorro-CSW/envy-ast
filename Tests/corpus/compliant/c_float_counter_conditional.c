/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_float_counter_conditional.c
* Description: Compliant case for MISRA C:2025 Rule 14.1 (R027).
********************************************************************************
*/

/* R027 compliant (Rule 14.1): a step taken only on some iterations is not taken on each, and
   an object whose address leaves the loop can be changed in a way nothing here can see; and
   MISRA's own compliant example, where the floating value does not change in the loop. */
#include <stdint.h>

typedef float  float32_t;
typedef double float64_t;

static void touch(float32_t *x);
static void touch(float32_t *x)
{
    *x = 0.0F;
}

static uint32_t read_u32(void);
static uint32_t read_u32(void)
{
    return 3U;
}

static void loops(float32_t f, volatile const uint8_t *b);
static void loops(float32_t f, volatile const uint8_t *b)
{
    float32_t g = f;
    uint32_t  u32a;

    while (g < 2.0F)
    {
        if (*b != 0U)
        {
            g += 0.1F;
        }
    }

    while (g < 4.0F)
    {
        g += 0.1F;
        touch(&g);
    }

    do
    {
        u32a = read_u32();
    } while (((float32_t)u32a - f) > 10.0F);
}
