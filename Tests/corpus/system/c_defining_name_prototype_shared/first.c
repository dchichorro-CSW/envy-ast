/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: first.c
* Description: Source file of the whole-program case c_defining_name_prototype_shared.
********************************************************************************
*/

/* R070 (5.8) / R071 (5.9) compliant, across units: defines g_low, clamp and apply_filter,
   whose parameters are named as their prototypes name them. */
#include <stdint.h>
#include "shared.h"

int32_t g_low = 0;

int32_t clamp(int32_t sample, int32_t bound)
{
    int32_t result = sample;

    if (result > bound)
    {
        result = bound;
    }

    if (result < g_low)
    {
        result = g_low;
    }

    return result;
}

int32_t apply_filter(filter_t filter, int32_t sample)
{
    return filter(sample, g_high) + second_total();
}
