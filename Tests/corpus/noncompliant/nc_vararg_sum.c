/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_vararg_sum.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.1 (R015).
********************************************************************************
*/

/* R015 non-compliant: uses the <stdarg.h> variable-argument facilities. */
#include <stdarg.h> //@ R015
static int sum_args(int count, ...);        //@ R207 R207
static int sum_args(int count, ...)         //@ R207 R207
{
    va_list ap;              //@ R015
    int total = 0;                          //@ R207
    va_start(ap, count);     //@ R015
    for (int i = 0; i < count; i = i + 1)   //@ R207
    {
        total = total + va_arg(ap, int);  //@ R015
    }
    va_end(ap);              //@ R015
    return total;
}
