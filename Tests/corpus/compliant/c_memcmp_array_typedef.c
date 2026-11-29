/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_memcmp_array_typedef.c
* Description: Compliant case for MISRA C:2025 Rule 21.16 (R163).
********************************************************************************
*/

/* R163 (Rule 21.16) compliant: arrays named by a typedef -- a hardware address as
   'uint8_t[6]', and a typedef of an array of those -- compared byte by byte. The typedef
   is seen through to the element type, as every dimension is. */
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

typedef uint8_t mac_t[ 6 ];
typedef mac_t   mac_pair_t[ 2 ];

static bool same_mac(const mac_t *x, const mac_t *y, const mac_pair_t *p, const mac_pair_t *q);
static bool same_mac(const mac_t *x, const mac_t *y, const mac_pair_t *p, const mac_pair_t *q)
{
    return (memcmp(x, y, sizeof (mac_t)) == 0) && (memcmp(p, q, sizeof (mac_pair_t)) == 0);
}
