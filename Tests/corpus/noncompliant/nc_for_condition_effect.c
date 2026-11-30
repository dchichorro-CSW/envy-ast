/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_condition_effect.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 non-compliant (Rule 14.2): the second clause must have no persistent side effect --
   no modification, and no access to a volatile object, which the glossary counts the same
   way. */
#include <stdint.h>

extern volatile uint32_t sensor_count;  //@ R088

static uint32_t drain(const char *text, uint32_t n);
static uint32_t drain(const char *text, uint32_t n)
{
    uint32_t i;
    uint32_t m = n;
    char     c;

    for (i = 0U; m-- > 0U; i++)                          //@ R028
    {
    }

    for (i = 0U; (c = text[ i ]) != '\0'; i++)          //@ R028 R119
    {
    }

    for (i = 0U; i < sensor_count; i++)                  //@ R028
    {
    }

    return i;
}
