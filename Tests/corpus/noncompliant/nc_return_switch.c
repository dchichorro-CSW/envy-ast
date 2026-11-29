/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_return_switch.c
* Description: Non-compliant C case: return switch.
********************************************************************************
*/

/* MISRA C:2025 categorises Rule 15.5 (a single point of exit) as **Disapplied** —
   the standard has withdrawn it, and Compliance 2020 §5.1 says violations of a
   disapplied guideline are disregarded altogether. R006's detector still exists, so
   that a project can re-apply the guideline in its re-categorization plan, but
   nothing is reported unless it does.

   This file therefore asserts silence: returns from several switch cases, which R006 would have reported. */
static int kind2(int x);                    //@ R207 R207
static int kind2(int x)   //@ R207 R207
{
    switch (x)
    {
        case 0:  return 0;
        default: return 1;
    }
}
