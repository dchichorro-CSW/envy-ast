/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pp_include_plain.c
* Description: Compliant case for MISRA C:2025 Rules 20.2 and 20.3 (R136, R137).
********************************************************************************
*/

/* R136 / R137 compliant: the header is named directly, in the form the language
   defines, with forward slashes and no comment-opening sequence. */
#include <stddef.h>

static size_t element_size(void);
static size_t element_size(void)
{
    return sizeof(int);
}
