/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_compound_literal_string.c
* Description: Compliant case for MISRA C:2025 Rules 9.2 and 9.3 (R090, R091).
********************************************************************************
*/

/* R090 (Rule 9.2) and R091 (Rule 9.3) compliant: a character array compound literal given
   a string, Rule 9.3's exception for a string literal, and structure literals whose
   members are all designated, each braced. */
#include <stdint.h>

struct named
{
    char     label[ 8 ];
    uint32_t value;
};

static uint32_t strings(uint32_t i);
static uint32_t strings(uint32_t i)
{
    const char        *text  = (const char[ 8 ]){ "abc" };
    const struct named entry = (struct named){ .label = "key", .value = 2U };
    const struct named other = (struct named){ .value = 3U, .label = { "val" } };

    return (uint32_t)text[ i % 8U ] + entry.value + other.value + (uint32_t)entry.label[ 0 ];
}
