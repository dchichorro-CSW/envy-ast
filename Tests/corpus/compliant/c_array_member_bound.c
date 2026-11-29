/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_array_member_bound.c
* Description: Compliant case for MISRA C:2025 Rule 18.1 (R122).
********************************************************************************
*/

/* R122 (18.1) compliant: constant indices that stay inside an array member or a single
   object, and the trailing placeholder of the C90 flexible-array idiom. A pointer one
   past a member's last element, or one past a single object, may be formed though not
   read; '*( &level + 0 )' reads the object itself. A one-element array at the end of a
   structure reached through a pointer is the idiom of a structure allocated larger
   than its declaration -- the declared bound is a placeholder, and an index past it says
   nothing certain. A union member of one element is treated the same way. */
#include <stdint.h>

struct samples
{
    int32_t values[10];
    int32_t count;
};

struct text
{
    int32_t length;
    char    chars[1];
};

union overlay                                //@ R133
{
    int32_t word;
    char    bytes[1];
};

static int32_t declared_objects(void);
static int32_t declared_objects(void)
{
    struct samples s      = { { 0 }, 0 };
    const int32_t* end    = &s.values[10];
    const int32_t* last   = s.values + 10;  //@ R125
    int32_t        result = s.values[9] + s.values[0];

    return result + (int32_t)(end - last);
}

static int32_t through_pointers(const struct samples* sp, const struct text* tp,
                                const union overlay* up);
static int32_t through_pointers(const struct samples* sp, const struct text* tp,
                                const union overlay* up)
{
    int32_t result = sp->values[9];

    result += (int32_t)tp->chars[3];
    result += (int32_t)up->bytes[2];

    return result;
}

static int32_t single_objects(void);
static int32_t single_objects(void)
{
    int32_t        level  = 4;
    const int32_t* end    = &level + 1;     //@ R125
    int32_t        result = *(&level + 0);  //@ R125

    result += (&level)[0];

    return result + ((end != &level) ? 1 : 0);
}
