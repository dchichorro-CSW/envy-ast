/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_memcmp_array_elements.c
* Description: Compliant case for MISRA C:2025 Rule 21.16 (R163).
********************************************************************************
*/

/* R163 (Rule 21.16) compliant: arrays of integers compared byte by byte, through a
   pointer to the whole array as well as through the decayed array. An array is judged by
   its elements, through every dimension, and has no padding of its own between them: a
   pointer to 'int32_t[2][3]' addresses the bytes '&a[0][0]' does, which the rule
   permits. */
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

struct header
{
    uint32_t salt[ 2 ];
};

static bool same(const int32_t a[ 2 ][ 3 ], const int32_t b[ 2 ][ 3 ],
                 const struct header *x, const struct header *y);
static bool same(const int32_t a[ 2 ][ 3 ], const int32_t b[ 2 ][ 3 ],
                 const struct header *x, const struct header *y)
{
    int32_t local_a[ 2 ][ 3 ] = { { 1, 2, 3 }, { 4, 5, 6 } };
    int32_t local_b[ 2 ][ 3 ] = { { 1, 2, 3 }, { 4, 5, 6 } };

    const bool whole   = memcmp(&local_a, &local_b, sizeof (local_a)) == 0;
    const bool decayed = memcmp(local_a, local_b, sizeof (local_a)) == 0;
    const bool rows    = memcmp(a, b, 6U * sizeof (int32_t)) == 0;
    const bool salts   = memcmp(&x->salt, &y->salt, sizeof (x->salt)) == 0;

    return whole && decayed && rows && salts;
}
