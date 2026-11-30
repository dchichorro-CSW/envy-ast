/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_memcmp_array_char.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.16 (R163).
********************************************************************************
*/

/* R163 (Rule 21.16) non-compliant: arrays of an essentially character type compared byte
   by byte -- a table of names, a typedef of a tag, and an array of those. An array is
   judged by its elements, and a character array usually holds a string, which a byte
   count compares past its terminator. */
#include <stdbool.h>
#include <string.h>

typedef char tag_t[ 4 ];

static bool same(const char (*a)[ 2 ][ 8 ], const char (*b)[ 2 ][ 8 ], const tag_t *t,
                 const tag_t *u, const tag_t v[ 3 ], const tag_t w[ 3 ]);
static bool same(const char (*a)[ 2 ][ 8 ], const char (*b)[ 2 ][ 8 ], const tag_t *t,
                 const tag_t *u, const tag_t v[ 3 ], const tag_t w[ 3 ])
{
    const bool names = memcmp(a, b, sizeof (*a)) == 0;                 //@ R163
    const bool tags  = memcmp(t, u, sizeof (*t)) == 0;                 //@ R163
    const bool lists = memcmp(v, w, 3U * sizeof (tag_t)) == 0;         //@ R163

    return names && tags && lists;
}
