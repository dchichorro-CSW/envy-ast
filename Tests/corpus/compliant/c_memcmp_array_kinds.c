/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_memcmp_array_kinds.c
* Description: Compliant case for MISRA C:2025 Rule 21.16 (R163).
********************************************************************************
*/

/* R163 (Rule 21.16) compliant: arrays of the other element types the rule permits --
   Booleans, an enumeration and pointers -- compared through a pointer to the whole
   array, each as its elements would be. */
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

enum colour
{
    RED,
    GREEN
};

static bool same_kinds(const bool (*f)[ 4 ], const bool (*g)[ 4 ], const enum colour (*c)[ 3 ],
                       const enum colour (*d)[ 3 ], const uint32_t *const (*p)[ 2 ],
                       const uint32_t *const (*q)[ 2 ]);
static bool same_kinds(const bool (*f)[ 4 ], const bool (*g)[ 4 ], const enum colour (*c)[ 3 ],
                       const enum colour (*d)[ 3 ], const uint32_t *const (*p)[ 2 ],
                       const uint32_t *const (*q)[ 2 ])
{
    return (memcmp(f, g, sizeof (*f)) == 0) && (memcmp(c, d, sizeof (*c)) == 0) &&
           (memcmp(p, q, sizeof (*p)) == 0);
}
