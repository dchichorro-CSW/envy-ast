/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_falloff_computed.c
* Description: Compliant case for MISRA C:2025 Rule 17.4 (R018).
********************************************************************************
*/

/* R018 compliant: the value is computed, then returned once at the end. */
static int scaled(int x, int k);            //@ R207 R207 R207
static int scaled(int x, int k)             //@ R207 R207 R207
{
    int r = x;                              //@ R207
    if (k > 1)
    {
        r = x * k;
    }
    return r;
}
