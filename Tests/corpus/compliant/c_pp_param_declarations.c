/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_param_declarations.c
* Description: Compliant case for MISRA C:2025 Rule 20.7 (R141).
********************************************************************************
*/

/* R141 compliant: macro parameters that are types and declared names, in the shapes
   a header that generates declarations writes -- every one of them reported when the
   rule began to read project headers on 2026-10-16, and found by the review of that
   change rather than by the reference builds, which contain none of them. They are
   all expanded, here or in the header, which shows each is the declaration it looks
   like.

   What is NOT here is as telling: `T *name`, `T (*name)[4]` and `name,` with nothing
   before them are the same tokens as an expression -- `a * b`, a call through `f`, an
   item of an initializer -- and nc_pp_param_declaration_edges.c reports them. */
#include <stdint.h>
#include "c_pp_param_declarations.h"

PD_HANDLE(pd_queue);
PD_FN_TYPE(int32_t, pd_callback_t);
PD_ROWS_TYPE(int32_t, pd_rows_t);
PD_STATIC_PTR(int32_t, pd_cursor);
static PD_CONST_PTR(int32_t, pd_view);
static PD_CONST_TEXT(pd_name) = "pd";
PD_STATIC_FN(int32_t, pd_hook);
PD_LATE_DECLARE(int32_t pd_late);

PD_PACKED(pd_wire) { uint8_t kind; uint32_t length; };

struct pd_bits
{
    PD_FIELD(uint32_t, low)
    PD_FLAG(ready)
    PD_WIDTH(uint32_t, high, 4U)
};

static PD_ALIGNED(uint8_t, pd_buffer)[4];

int32_t** pd_table = (int32_t**)0;

int32_t pd_optional(void)
{
    static const int32_t value = 1;
    volatile int32_t     level = 0;
    struct pd_bits       bits  = { 0U, 0U, 0U };
    int32_t              sum   = 0;

    pd_cursor = (int32_t*)0;
    pd_view   = (const int32_t*)0;
    pd_hook   = (int32_t (*)(int32_t))0;
    pd_late   = 0;

    sum = *PD_CONST_CAST(int32_t, &value) + *PD_VOLATILE_CAST(int32_t, &level);
    sum = sum + (int32_t)bits.low + (int32_t)pd_buffer[0];
    sum = sum + (int32_t)sizeof(struct pd_wire) + (int32_t)sizeof(pd_queue);
    sum = sum + (int32_t)sizeof(pd_rows_t) + (int32_t)sizeof(pd_callback_t);
    sum = sum + (int32_t)sizeof(pd_name);

    return sum;
}
