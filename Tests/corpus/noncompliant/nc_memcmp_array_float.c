/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_memcmp_array_float.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.16 (R163).
********************************************************************************
*/

/* R163 (Rule 21.16) non-compliant: arrays of a floating type compared byte by byte -- a
   matrix through a pointer to the whole array, a typedef of a vector, and an array of
   arrays. An array is judged by its elements, and one floating value can have more than
   one representation. */
#include <stdbool.h>
#include <string.h>

typedef float  vector3_t[ 3 ];
typedef double matrix_t[ 2 ][ 2 ];

static bool same(const matrix_t *m, const matrix_t *n, const vector3_t *u, const vector3_t *v,
                 const vector3_t w[ 2 ], const vector3_t z[ 2 ]);
static bool same(const matrix_t *m, const matrix_t *n, const vector3_t *u, const vector3_t *v,
                 const vector3_t w[ 2 ], const vector3_t z[ 2 ])
{
    const bool matrices = memcmp(m, n, sizeof (*m)) == 0;              //@ R163
    const bool vectors  = memcmp(u, v, sizeof (*u)) == 0;              //@ R163
    const bool rows     = memcmp(w, z, 2U * sizeof (vector3_t)) == 0;  //@ R163

    return matrices && vectors && rows;
}
