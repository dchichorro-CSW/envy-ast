/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_compare_byte_arrays.c
* Description: Compliant case for MISRA C:2025 Rule 21.14 (R161).
********************************************************************************
*/

/* R161 (21.14) compliant: memcmp over arrays that are not null-terminated strings in the
   rule's sense. An array of uint8_t, unsigned char or signed char initialised from a literal
   is essentially unsigned or signed, not essentially character, and comparing its bytes is
   comparing numbers -- each was reported until 2026-10-16. A character array is not taken for
   a string where the block cannot show one: compared before anything was copied into it,
   filled byte by byte after the copy, or copied into with strncpy, which need not write the
   terminator.

   Rule 21.16 says nothing against the first three, and asks the same question of the rest a
   different way, so R163 rides along where a character array is compared; R162 (21.15) where
   two of them compare different element types, and R207 (Dir 4.6) on unsigned char itself. */

#include <stdint.h>
#include <string.h>

static const uint8_t       g_magic[]  = "RIFF";
static const unsigned char g_prefix[] = "PK"; //@ R207
static const int8_t        g_marker[] = "AB";

static char g_left[12];
static char g_right[12];

static int32_t matches_header(const uint8_t* header);
static int32_t matches_header(const uint8_t* header)
{
    int32_t found = 0;

    found += (memcmp(header, g_magic, 4U) == 0) ? 1 : 0;
    found += (memcmp(header, g_prefix, 2U) == 0) ? 1 : 0;
    found += (memcmp(header, g_marker, 2U) == 0) ? 1 : 0; //@ R162

    return found;
}

static int32_t compared_before_copying(void);
static int32_t compared_before_copying(void)
{
    const int32_t same = memcmp(g_left, g_right, sizeof(g_left)); //@ R163

    (void)strcpy(g_left, "abc");

    return same;
}

static int32_t overwritten_after_copying(void);
static int32_t overwritten_after_copying(void)
{
    (void)strcpy(g_left, "abc");
    (void)memset(g_left, 'x', sizeof(g_left)); //@ R098

    return memcmp(g_left, g_right, sizeof(g_left)); //@ R163
}

static int32_t copied_with_a_bound(const char* source);
static int32_t copied_with_a_bound(const char* source)
{
    (void)strncpy(g_left, source, sizeof(g_left));

    return memcmp(g_left, g_right, sizeof(g_left)); //@ R163
}
