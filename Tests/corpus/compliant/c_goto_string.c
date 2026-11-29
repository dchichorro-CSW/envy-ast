/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_goto_string.c
* Description: Compliant case for MISRA C:2025 Rule 15.1 (R002).
********************************************************************************
*/

/* R002 compliant, false-positive guard: "goto" appears only in a string. */
static const char* describe(int mode);      //@ R207
static const char* describe(int mode)       //@ R207
{
    return (mode == 0) ? "no goto used" : "structured only";
}
