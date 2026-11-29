/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_memcmp_array_struct.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.16 (R163).
********************************************************************************
*/

/* R163 (Rule 21.16) non-compliant: arrays of structures and of unions compared byte by
   byte. An array is judged by its elements, and a structure's or a union's padding holds
   unspecified values, so two arrays whose members are all equal can still compare as
   different -- through the decayed array, through a pointer to the whole array and
   through a typedef of one. The union keyword is Rule 19.2's (R133). */
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

struct pair
{
    uint8_t  tag;
    uint32_t value;
};

union cell                                  //@ R133
{
    uint8_t  narrow;
    uint32_t wide;
};

typedef struct pair pair_row_t[ 4 ];

static bool same(const struct pair a[ 2 ], const struct pair b[ 2 ], const union cell (*c)[ 2 ],
                 const union cell (*d)[ 2 ], const pair_row_t *r, const pair_row_t *s);
static bool same(const struct pair a[ 2 ], const struct pair b[ 2 ], const union cell (*c)[ 2 ],
                 const union cell (*d)[ 2 ], const pair_row_t *r, const pair_row_t *s)
{
    const bool pairs = memcmp(a, b, 2U * sizeof (struct pair)) == 0;   //@ R163
    const bool cells = memcmp(c, d, sizeof (*c)) == 0;                 //@ R163
    const bool rows  = memcmp(r, s, sizeof (*r)) == 0;                 //@ R163

    return pairs && cells && rows;
}
