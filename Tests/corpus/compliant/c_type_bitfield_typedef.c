/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_type_bitfield_typedef.c
* Description: Compliant case for MISRA C:2025 Rule 6.1 (R073).
********************************************************************************
*/

/* R073 (6.1) compliant: bit-field types whose signedness is written down, whether
   directly, through a macro, or at the end of a chain of typedefs -- and the exact-width
   types of <stdint.h>, which the library defines with the sign they name. */
#include <stdbool.h>
#include <stdint.h>

#define FIELD_UINT unsigned int

typedef unsigned int  field_u32_t;
typedef field_u32_t   chained_u32_t;
typedef signed short  field_s16_t;
typedef FIELD_UINT    macro_u32_t;

struct fields
{
    field_u32_t   a : 2;
    chained_u32_t b : 2;
    field_s16_t   c : 2;
    FIELD_UINT    d : 2;
    macro_u32_t   e : 2;
    int32_t       f : 4;
    uint8_t       g : 3;
    bool          h : 1;
};

static struct fields s_fields;

static int32_t first(void);
static int32_t first(void)
{
    return (int32_t)s_fields.a + (int32_t)s_fields.f;
}
