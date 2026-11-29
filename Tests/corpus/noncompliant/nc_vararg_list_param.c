/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_vararg_list_param.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.1 (R015).
********************************************************************************
*/

/* R015 non-compliant: a va_list parameter and a va_arg extraction. */
#include <stdarg.h> //@ R015
static int first_int(va_list ap);   //@ R015 R207
static int first_int(va_list ap)     //@ R015 R207
{
    return va_arg(ap, int);   //@ R015
}
