/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_variable_length_sizeof.c
* Description: Compliant case for MISRA C:2025 Rule 18.8 (R129).
********************************************************************************
*/

/* R129 (18.8) compliant: sizeof and _Alignof over array types whose size is a constant
   expression -- written out, behind a typedef, as the type a pointer addresses, and as
   the object an expression names. Nothing here has a size that is worked out while the
   program runs. */
#include <stddef.h>
#include <stdint.h>

typedef int32_t fixed_row_t[8];

static size_t sizes(void);
static size_t sizes(void)
{
    const int32_t values[4] = { 0, 1, 2, 3 };
    size_t        total     = sizeof(int32_t[4]);

    total += sizeof(fixed_row_t);
    total += sizeof(int32_t (*)[4]);
    total += sizeof(values);
    total += _Alignof(int32_t[4]);

    return total;
}
