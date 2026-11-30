/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_overlapping_full_copy.c
* Description: Compliant case for MISRA C:2025 Rule 19.1 (R132).
********************************************************************************
*/

/* R132 (19.1) compliant: copies that do not move bytes over themselves. A length of
   zero copies nothing; memmove is defined on overlapping ranges, completely overlapping
   ones included; two ranges of one array that do not meet are disjoint; and two calls
   to the same function may return two different buffers, so a call spelled twice is not
   one object. */
#include <stdint.h>
#include <string.h>

struct record
{
    uint8_t bytes[8];
};

static uint8_t*       next_buffer(void);
static struct record* record_at(uint32_t index);

static void separate_ranges(void);
static void separate_ranges(void)
{
    uint8_t buffer[16] = { 0 };

    /* No byte is copied, so nothing overlaps -- but a zero length is not the positive
       length Rule 21.18 asks for. */
    (void)memcpy(buffer, buffer, 0U);                   //@ R165
    (void)memmove(buffer, buffer, sizeof(buffer));
    (void)memmove(&buffer[3], &buffer[3], 4U);
    (void)memcpy(&buffer[8], &buffer[0], 8U);
    (void)memcpy(next_buffer() + 1, next_buffer(), 8U);  //@ R125
    (void)memcpy(next_buffer(), next_buffer(), 4U);
    (void)memcpy(record_at(1U)->bytes, record_at(1U)->bytes, 4U);
}
