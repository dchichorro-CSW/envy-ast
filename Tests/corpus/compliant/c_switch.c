/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_switch.c
* Description: Compliant case for MISRA C:2025 Rule 15.6 (R001).
********************************************************************************
*/

/* R001 compliant: a switch with a compound-statement body. */
static int kind(int x);                     //@ R207 R207
static int kind(int x)                      //@ R207 R207
{
    int r;                                  //@ R207
    switch (x)
    {
        case 0:  r = 0; break;
        default: r = 1; break;
    }
    return r;
}
