/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: second.c
* Description: Source file of the whole-program case c_defining_name_prototype_shared.
********************************************************************************
*/

/* Defines g_high and reads first.c's names, so that each object and function with
   external linkage is used beyond its own file. */
#include <stdint.h>
#include "shared.h"

int32_t g_high = 100;

int32_t second_total(void)
{
    return g_low + g_high;
}

int32_t second_run(int32_t sample)
{
    return apply_filter(&clamp, sample) + clamp(sample, g_high);
}
