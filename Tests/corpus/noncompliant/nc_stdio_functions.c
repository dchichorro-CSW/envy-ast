/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stdio_functions.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.6 (R153).
********************************************************************************
*/

/* R153 non-compliant: the input/output functions of <stdio.h>. The rule names the
   functions, not the header, and covers every use of the identifier — a call, and
   an address taken for a callback.

   Each of these returns a status nobody looks at, so R020 (17.7) is expected on
   the same lines. */
#include <stdio.h>

static void emit(const char *text);
static void emit(const char *text)
{
    FILE *f;

    printf("%s\n", text);          //@ R020 R153
    f = fopen("out.txt", "w");     //@ R153

    if (f != NULL)
    {
        fputs(text, f);            //@ R020 R153
        fclose(f);                 //@ R020 R153
    }
}

/* Taking the address is a use of the identifier too. */
typedef int (*Writer)(const char *);    //@ R034

static Writer pick(void);
static Writer pick(void)
{
    return &puts;   //@ R153
}
