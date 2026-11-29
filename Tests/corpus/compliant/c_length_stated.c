/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_length_stated.c
* Description: Compliant case for MISRA C:2025 Rule 21.18 (R165).
********************************************************************************
*/

/* R165 (21.18) compliant: the length fits what the pointer has left of its array, or it is
   not a value the source states -- a local written again before the call, or one whose
   address is handed out, holds whatever the paths left in it, and nothing is claimed. Rule
   18.4 has its own say about the '+', so R125 rides along there. */

#include <stdint.h>
#include <string.h>

static void adjust_length(size_t* length);

static void length_from_a_local_that_fits(const uint8_t* source);
static void length_from_a_local_that_fits(const uint8_t* source)
{
    uint8_t buffer[8];
    size_t  length = 8U;

    (void)memcpy(buffer, source, length);
}

static void from_an_element_with_room(const uint8_t* source);
static void from_an_element_with_room(const uint8_t* source)
{
    uint8_t buffer[8];

    (void)memcpy(&buffer[4], source, 4U);
}

static void from_an_offset_with_room(void);
static void from_an_offset_with_room(void)
{
    uint8_t buffer[16];

    (void)memset(buffer + 12, 0, 4U);           //@ R125
}

static void length_written_again(const uint8_t* source, int32_t shorter);
static void length_written_again(const uint8_t* source, int32_t shorter)
{
    uint8_t buffer[4];
    size_t  length = 8U;

    if (shorter != 0)
    {
        length = 4U;
    }

    (void)memcpy(buffer, source, length);
}

static void length_handed_out(const uint8_t* source);
static void length_handed_out(const uint8_t* source)
{
    uint8_t buffer[4];
    size_t  length = 8U;

    adjust_length(&length);

    (void)memcpy(buffer, source, length);
}

static void from_the_last_element(uint8_t value);
static void from_the_last_element(uint8_t value)
{
    uint8_t buffer[8];

    (void)memset(&buffer[7], (int32_t)value, 1U);
}

static void from_an_unknown_element_within_the_array(const uint8_t* source, size_t at);
static void from_an_unknown_element_within_the_array(const uint8_t* source, size_t at)
{
    uint8_t buffer[4];

    (void)memcpy(&buffer[at], source, 4U);
}

static void from_an_offset_held_in_a_local_with_room(const uint8_t* source);
static void from_an_offset_held_in_a_local_with_room(const uint8_t* source)
{
    uint8_t buffer[8];
    size_t  at = 4U;

    (void)memcpy(buffer + at, source, 4U);      //@ R125
}

static void from_an_offset_written_again(const uint8_t* source, int32_t further);
static void from_an_offset_written_again(const uint8_t* source, int32_t further)
{
    uint8_t buffer[8];
    size_t  at = 2U;

    if (further != 0)
    {
        at = 4U;
    }

    (void)memcpy(buffer + at, source, 4U);      //@ R125
}
