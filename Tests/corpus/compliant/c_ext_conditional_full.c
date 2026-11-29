/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ext_conditional_full.c
* Description: Compliant case for MISRA C:2025 Dir 1.2 (R202).
********************************************************************************
*/

/* R202 (Dir 1.2) compliant: the conditional operator written with all three of its
   operands, the Standard's form of what 'a ?: b' abbreviates -- and the abbreviation
   kept in a header the compiler treats as the implementation's, where it is the
   library's business and not the project's. */
#include <stddef.h>
#include <stdint.h>
#include "c_ext_conditional_full.h"

static int32_t pick_full(int32_t a, const int32_t *p, const int32_t *q);
static int32_t pick_full(int32_t a, const int32_t *p, const int32_t *q)
{
    const int32_t  value  = (a != 0) ? a : 5;
    const int32_t *chosen = (p != NULL) ? p : q;
    const int32_t  vendor = VENDOR_OR_ZERO( value );

    return value + *chosen + vendor;
}
