/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_basic_numeric_type.c
* Description: Compliant case for MISRA C:2025 Dir 4.6 (R207).
********************************************************************************
*/

/* R207 (Dir 4.6) compliant: every object is declared with a typedef that states width and
   signedness.

   The last group is the exemptions, each from the guideline rather than from convenience:
   main's signature is the language's, plain char is the type for text, the floating types
   the directive excludes outright, a typedef declaration is where a basic type
   legitimately appears — that declaration *is* the vehicle being defined, provided its
   name states the width it fixes — and a bit-field, which the directive's third
   exception lets be declared with a basic type directly. */

#include <stdint.h>

static int32_t  s_count;
static uint32_t s_flags;
static int64_t  s_ticks;
static int16_t  s_offset;
static uint8_t  s_byte;
static int8_t   s_delta;

static int32_t  s_values[4];
static int64_t* s_cursor;

struct Frame
{
    int32_t  tag;
    uint32_t length;
    uint8_t  version;
};

static int32_t accumulate(int32_t first, int32_t second);
static int32_t accumulate(int32_t first, int32_t second)
{
    return first + second + s_count;
}

/* The vehicle itself: a basic type appears here because this is what defines the typedef,
   and the name says which width it fixes. */
typedef unsigned int project_word32_t;

static project_word32_t s_word;

/* A bit-field may name a basic type directly (Exception 3). */
struct packed_flags
{
    unsigned int ready : 1;
    unsigned int mode  : 3;
};

static struct packed_flags s_flags_word;

/* Text, not a number. */
static char        s_letter;
static const char* s_name;

/* The directive excludes the floating types: their characteristics involve more than
   width. */
static float  s_ratio;
static double s_precise;

static uint32_t use_them(void);
static uint32_t use_them(void)
{
    uint32_t total = s_flags + s_word;

    total += (uint32_t)s_letter;
    total += (uint32_t)s_ratio;
    total += (uint32_t)s_precise;
    total += (uint32_t)s_byte;
    total += (uint32_t)s_delta;
    total += (uint32_t)s_offset;
    total += (uint32_t)s_ticks;
    total += (uint32_t)s_values[0];
    total += (uint32_t)accumulate(1, 2);

    if ((s_name != NULL) && (s_cursor != NULL))
    {
        total += 1U;
    }

    return total;
}
