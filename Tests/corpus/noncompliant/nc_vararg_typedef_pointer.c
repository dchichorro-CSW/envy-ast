/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_vararg_typedef_pointer.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.1 (R015).
********************************************************************************
*/

/* R015 non-compliant (Rule 17.1): a typedef of va_list, a pointer to one, an array of them,
   and an object declared through the alias. */
#include <stdarg.h> //@ R015
#include <stdint.h>

typedef va_list my_list_t;                 //@ R015

static va_list *saved_list;                //@ R015
static va_list lists[ 2 ];                 //@ R015

static void keep(va_list *p);              //@ R015
static void keep(va_list *p)               //@ R015
{
    saved_list = p;
}

static uint32_t first(void);
static uint32_t first(void)
{
    my_list_t alias;                       //@ R015
    (void)alias;
    keep(&lists[ 0 ]);
    return 0U;
}
