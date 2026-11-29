/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_union_keyword_use.c
* Description: Compliant case for MISRA C:2025 Rule 19.2 (R133).
********************************************************************************
*/

/* R133 (19.2): the uses of a union that raise no finding of their own. A union this unit
   defines is reported once, at its definition, however often its name is written with
   the keyword afterwards -- a second finding at every use would bury the one that says
   what to change. A typedef name written without the keyword is not the keyword, and a
   system header's macro that writes it is the library's spelling. */
#include <stdint.h>
#include "c_union_keyword_use.h"

union local_value                             //@ R133
{
    int32_t integer;
    float   real;
};

static union local_value g_local;
static vendor_word_t     g_vendor;

static int32_t sizes(const union local_value* value);
static int32_t sizes(const union local_value* value)
{
    int32_t total = (int32_t)sizeof(union local_value);

    total += (int32_t)VENDOR_WORD_SIZE;
    total += value->integer + g_local.integer + (int32_t)g_vendor.integer;

    return total;
}
