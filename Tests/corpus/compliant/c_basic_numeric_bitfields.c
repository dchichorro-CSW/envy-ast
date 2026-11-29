/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_basic_numeric_bitfields.c
* Description: Compliant case for MISRA C:2025 Dir 4.6 (R207).
********************************************************************************
*/

/* R207 (Dir 4.6) compliant: a bit-field may be declared with a basic type directly --
   the directive's third exception, since the width is the field's own and is written
   beside it. Until 2026-10-17 each of these was reported. Every field states its
   signedness, which is Rule 6.1's separate question. */
#include <stdint.h>

struct register_fields
{
    unsigned int  ready   : 1;
    signed int    offset  : 4;
    unsigned int  channel : 3;
    unsigned char spare   : 2;
};

static struct register_fields s_fields;

static uint32_t channel_of(void);
static uint32_t channel_of(void)
{
    return (uint32_t)s_fields.channel;
}
