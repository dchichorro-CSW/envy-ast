/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_length_stated.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.18 (R165).
********************************************************************************
*/

/* R165 (21.18) non-compliant: a length the source states that is not positive, or does not
   fit what the pointer has left of its array. Three shapes reported since 2026-10-16: a length
   held in a local the function never writes after its declaration, a length of zero, and an
   argument that points part-way into an array -- an element's address, or an offset from the
   array -- which has only the rest of the array beyond it. The offset may be a constant or a
   local stated the way a length is; one that is not stated, or a pointer to the array in
   place of the array, still has no more than the whole array beyond it, so a length longer
   than the array is reported whatever the offset (the review of 2026-10-16 found those three
   lost). Rule 18.4 has its own say about the '+', so R125 rides along there. */

#include <stdint.h>
#include <string.h>

static void length_from_a_local(const uint8_t* source);
static void length_from_a_local(const uint8_t* source)
{
    uint8_t buffer[4];
    size_t  length = 8U;

    (void)memcpy(buffer, source, length);       //@ R165
}

static void length_of_zero(uint8_t* destination, const uint8_t* source);
static void length_of_zero(uint8_t* destination, const uint8_t* source)
{
    (void)memmove(destination, source, 0U);     //@ R165
}

static void from_an_element_on(const uint8_t* source);
static void from_an_element_on(const uint8_t* source)
{
    uint8_t buffer[8];

    (void)memcpy(&buffer[6], source, 4U);       //@ R165
}

static void from_an_offset_on(void);
static void from_an_offset_on(void)
{
    uint8_t buffer[16];

    (void)memset(buffer + 12, 0, 5U);           //@ R125 R165
}

static void length_of_zero_from_a_local(uint8_t* destination);
static void length_of_zero_from_a_local(uint8_t* destination)
{
    size_t length = 0U;

    (void)memset(destination, 0, length);       //@ R165
}

static int32_t compared_over_nothing(const uint8_t* left, const uint8_t* right);
static int32_t compared_over_nothing(const uint8_t* left, const uint8_t* right)
{
    return memcmp(left, right, 0U);             //@ R165
}

static void length_from_a_local_too_long(const char* source);
static void length_from_a_local_too_long(const char* source)
{
    char   name[6];
    size_t length = 10U;

    (void)strncpy(name, source, length);        //@ R165
}

static void length_from_a_local_counted_down(const uint8_t* source);
static void length_from_a_local_counted_down(const uint8_t* source)
{
    uint8_t      buffer[8];
    const size_t room   = sizeof(buffer);
    size_t       length = room + 1U;

    (void)memmove(buffer, source, length);      //@ R165
}

static void from_an_unknown_element_on(const uint8_t* source, size_t at);
static void from_an_unknown_element_on(const uint8_t* source, size_t at)
{
    uint8_t buffer[4];

    (void)memcpy(&buffer[at], source, 8U);      //@ R165
}

static void from_an_unknown_offset_on(const uint8_t* source, size_t at);
static void from_an_unknown_offset_on(const uint8_t* source, size_t at)
{
    uint8_t buffer[4];

    (void)memcpy(buffer + at, source, 8U);      //@ R125 R165
}

static void from_a_pointer_to_the_array_on(const uint8_t* source);
static void from_a_pointer_to_the_array_on(const uint8_t* source)
{
    uint8_t  buffer[4];
    uint8_t* cursor = buffer;

    (void)memcpy(cursor + 1, source, 8U);       //@ R125 R165
}

static void from_an_offset_written_first(const uint8_t* source);
static void from_an_offset_written_first(const uint8_t* source)
{
    uint8_t buffer[8];

    (void)memcpy(4U + buffer, source, 6U);      //@ R125 R165
}

static void from_an_offset_held_in_a_local(const uint8_t* source);
static void from_an_offset_held_in_a_local(const uint8_t* source)
{
    uint8_t buffer[8];
    size_t  at = 6U;

    (void)memcpy(buffer + at, source, 4U);      //@ R125 R165
}

static void from_the_end_of_the_array(void);
static void from_the_end_of_the_array(void)
{
    uint8_t buffer[8];

    (void)memset(&buffer[8], 0, 1U);            //@ R165
}
