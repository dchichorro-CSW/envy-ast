/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_array_bound_through_cast.c
* Description: Compliant case for MISRA C:2025 Rule 18.1 (R122).
********************************************************************************
*/

/* R122 (18.1) compliant: an object seen through a pointer to a character type. Such a
   pointer addresses the object's bytes, so the array it walks has as many elements as
   the object has bytes -- the rule's third note -- and not the one element an object
   that is not an array counts as. An explicit cast therefore ends the walk that reads a
   bound off '&x'; that bound is not computed, and nothing is claimed. */
#include <stdint.h>

struct record
{
    int32_t first;
    int32_t second;
};

static int32_t bytes_of_word(void);
static int32_t bytes_of_word(void)
{
    const uint32_t word = 0x01020304U;

    return (int32_t)((const uint8_t*)&word)[3];
}

static int32_t bytes_of_record(void);
static int32_t bytes_of_record(void)
{
    const struct record r = { 1, 2 };

    return (int32_t)((const uint8_t*)&r)[5];
}

static int32_t bytes_of_level(void);
static int32_t bytes_of_level(void)
{
    const int16_t level = 7;

    return (int32_t)((const unsigned char*)&level)[1];
}

static int32_t array_bound_through_cast(void);
static int32_t array_bound_through_cast(void)
{
    return bytes_of_word() + bytes_of_record() + bytes_of_level();
}
