/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_switch_full.c
* Description: Compliant case for MISRA C:2025 Rules 16.4, 16.5 and 16.6 (R011, R012, R013).
********************************************************************************
*/

/* R011/R012/R013 compliant: default present, last, with two case clauses. */
static int full(int x);                     //@ R207 R207
static int full(int x)                      //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        case 0:  r = 1; break;
        case 1:  r = 2; break;
        default: r = 9; break;
    }
    return r;
}
