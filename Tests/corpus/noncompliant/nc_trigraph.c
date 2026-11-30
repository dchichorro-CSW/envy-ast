/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_trigraph.c
* Description: Non-compliant case for MISRA C:2025 Rule 4.2 (R062).
********************************************************************************
*/

/* R062 non-compliant: trigraphs. Two question marks and a third character are
   replaced in the first phase of translation — before comments are removed, before
   string literals mean anything, before the preprocessor runs. So the text does not
   mean what it appears to.

   The standard's own example is a date format string whose question marks become
   tildes and a bracket. */

#include "nc_trigraph.h"

static void emit(void);
static void emit(void)
{
    const char *hint = "(Date should be in the form ??-??-??)";   //@ R062 R062 R062

    take(hint);
}
