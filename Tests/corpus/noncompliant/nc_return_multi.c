/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_return_multi.c
* Description: Non-compliant C case: return multi.
********************************************************************************
*/

/* MISRA C:2025 categorises Rule 15.5 (a single point of exit) as **Disapplied** —
   the standard has withdrawn it, and Compliance 2020 §5.1 says violations of a
   disapplied guideline are disregarded altogether. R006's detector still exists, so
   that a project can re-apply the guideline in its re-categorization plan, but
   nothing is reported unless it does.

   This file therefore asserts silence: several return statements, which R006 would have reported. */
static int sign(int x);                     //@ R207 R207
static int sign(int x)   //@ R207 R207
{
    if (x > 0)
    {
        return 1;
    }
    if (x < 0)
    {
        return -1;
    }
    return 0;
}
