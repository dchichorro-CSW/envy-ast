/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pp_keyword_macro.c
* Description: Non-compliant case for MISRA C:2025 Rule 20.4 (R138).
********************************************************************************
*/

/* R138 non-compliant: defines macros whose names are keywords, which Rule 20.4
   forbids — such a definition changes the meaning of the language itself wherever
   the macro is visible. */
#define inline   __inline    //@ R138 R055
#define const                //@ R138 R055
#define volatile             //@ R138 R055

static int scaled(int value);               //@ R207 R207
static int scaled(int value)                //@ R207 R207
{
    return value * 2;
}
