/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_vararg_member.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.1 (R015).
********************************************************************************
*/

/* R015 non-compliant (Rule 17.1): va_list is one of the features of <stdarg.h>, and a member
   of a structure or a union is a use of it as surely as a variable is. */
#include <stdarg.h> //@ R015
#include <stdint.h>

struct holder_t
{
    va_list  ap;                     //@ R015
    uint32_t count;
};

union either_t                       //@ R133
{
    va_list  ap;                     //@ R015
    uint32_t raw;
};

static uint32_t count_of(const struct holder_t *h, const union either_t *e);
static uint32_t count_of(const struct holder_t *h, const union either_t *e)
{
    return h->count + e->raw;
}
