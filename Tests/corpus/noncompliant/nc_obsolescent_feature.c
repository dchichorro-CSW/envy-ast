/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_obsolescent_feature.c
* Description: Non-compliant case for MISRA C:2025 Rule 1.5 (R050).
********************************************************************************
*/

/* R050 non-compliant: features the C Standard has announced as obsolescent. They are
   still legal, but the Standard has said each is a candidate for withdrawal, so code
   using one is on a path to not compiling.

   Three of Appendix F's ten features are reported here; the others are reported
   under their own guideline, which is what the appendix's comment column says. */
#include <stdbool.h>

/* A storage-class specifier written somewhere other than first. */
int static g_first_form = 0;   //@ R050 R207

const static int g_second_form = 1;   //@ R050 R207

/* Taking over the Boolean names the standard header supplies. */
#undef bool   //@ R050 R139 R149
#define bool int   //@ R050 R149

static int use(void);                       //@ R207
static int use(void)                        //@ R207
{
    const bool flag = (g_first_form == 0) ? 1 : 0; //@ R207

    return (int)flag + g_second_form;
}
