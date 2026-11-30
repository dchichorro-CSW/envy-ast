/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_def_undeclared.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.4 (R042).
********************************************************************************
*/

/* R042 non-compliant: external definitions that no declaration precedes. With
   nothing to check them against, a definition can drift away from the interface
   its callers were handed and nothing will say so.

   A TENTATIVE definition is one thing or the other depending on what follows it,
   and both shapes are here. 'count' is followed by a compatible definition, so it
   is acting as that definition's declaration and is compliant -- this file said
   otherwise until 2026-09-16, and a closer reading of the rule corrected it.
   'pending' has nothing after it, so it becomes the definition itself, initialised
   to zero, and wants a declaration before it like any other. */
int g_total = 7;   //@ R042 R207

int count;                                  //@ R207
int count = 3;                              //@ R207

int pending;       //@ R042 R207

int scale(int x)   //@ R042 R207 R207
{
    return (x * g_total) + count + pending;
}
