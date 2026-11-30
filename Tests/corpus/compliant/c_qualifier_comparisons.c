/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_qualifier_comparisons.c
* Description: Compliant case for MISRA C:2025 Rule 11.8 (R110).
********************************************************************************
*/

/* R110 (11.8) compliant: nothing dropped where a value is assigned. Comparing pointers
   of differently qualified types makes Clang convert one operand to the other's type,
   with no diagnostic and nothing assigned through the result -- that is not a
   conversion this rule is about, and `v == cv` was reported until 2026-10-16. Adding a
   qualifier is always allowed. */
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

static const int32_t* g_view;

static bool compare_qualified(int32_t* plain, const int32_t* fixed, void* generic, const void* seen,
                       volatile int32_t* device);
static bool compare_qualified(int32_t* plain, const int32_t* fixed, void* generic, const void* seen,
                       volatile int32_t* device)
{
    const int32_t* widened = plain;

    *plain  = 0;
    *device = 1;
    (void)memset(generic, 0, 1U);

    g_view = plain;

    return (plain == fixed) || (generic == seen) || (plain != device) || (plain < fixed) ||
           (widened == fixed);
}
