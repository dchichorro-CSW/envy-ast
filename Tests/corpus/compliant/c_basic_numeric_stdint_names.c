/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_basic_numeric_stdint_names.c
* Description: Compliant case for MISRA C:2025 Dir 4.6 (R207).
********************************************************************************
*/

/* R207 (Dir 4.6) compliant in C90: a project defining its own equivalents of the
   <stdint.h> types, which the directive tells a C90 project to do. Four of them state no
   width in figures -- the pointer-holding and the greatest-width types -- and until the
   review of 2026-10-17 those four were reported as typedefs naming no width, though they
   are the very vehicle the directive asks for. In C90 none of these names is the
   library's, the edition having no <stdint.h>. The standard is chosen below, in excluded
   code, because C90 has no line comment. */
typedef signed int     int32_t;
typedef unsigned int   uint32_t;
typedef signed short   int_least16_t;
typedef signed long    intptr_t;
typedef unsigned long  uintptr_t;
typedef signed long    intmax_t;
typedef unsigned long  uintmax_t;

static intptr_t      s_offset;
static uintptr_t     s_address;
static intmax_t      s_widest;
static uintmax_t     s_widest_unsigned;
static int_least16_t s_small;

static int32_t total(void);
static int32_t total(void)
{
    return (int32_t)s_offset + (int32_t)s_address + (int32_t)s_widest +
           (int32_t)s_widest_unsigned + (int32_t)s_small;
}

#if 0
//@std c90
#endif
