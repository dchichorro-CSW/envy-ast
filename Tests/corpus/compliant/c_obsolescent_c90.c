/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_obsolescent_c90.c
* Description: Compliant case for MISRA C:2025 Rule 1.5 (R050).
********************************************************************************
*/

/* R050 (1.5) compliant in C90: the rule applies to C99 and later, and C90 is not asked.
   A storage class written second and a program's own 'bool' were reported in a C90 unit
   until 2026-10-17 -- and in C90 'bool', 'true' and 'false' are not even the library's,
   the edition having no <stdbool.h>. The standard is chosen below, in excluded code,
   because C90 has no line comment. */
typedef signed int   int32_t;
typedef unsigned char uint8_t;

#define bool  uint8_t
#define true  ((bool)1)
#define false ((bool)0)

int32_t static s_count = 0;

static bool is_zero(void);
static bool is_zero(void)
{
    return (s_count == 0) ? true : false;
}

#if 0
//@std c90
#endif
