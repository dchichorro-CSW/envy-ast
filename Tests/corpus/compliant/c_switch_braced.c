/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_switch_braced.c
* Description: Compliant case for MISRA C:2025 Rule 16.3 (R010).
********************************************************************************
*/

/* R010 compliant: each clause is a braced block ending in break. */
static int classify2(int x);                //@ R207 R207
static int classify2(int x)                 //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        case 0:
        {
            r = 1;
            break;
        }
        default:
        {
            r = 9;
            break;
        }
    }
    return r;
}
