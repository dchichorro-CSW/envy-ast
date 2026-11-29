/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_vararg_sizeof_cast.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.1 (R015).
********************************************************************************
*/

/* R015 non-compliant (Rule 17.1): the type named in sizeof and in a cast is written in the
   program, and was not reported before 2026-10-17. */
#include <stdarg.h> //@ R015
#include <stdint.h>

static uint32_t list_size(void);
static uint32_t list_size(void)
{
    return (uint32_t)sizeof(va_list);      //@ R015
}

static const void *as_list(const void *p);
static const void *as_list(const void *p)
{
    return (const va_list *)p;             //@ R015 R108
}
