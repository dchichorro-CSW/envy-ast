/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cond_int.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.4 (R030).
********************************************************************************
*/

/* R030 non-compliant: an integer used directly as an if condition. */
static int use(int n);                      //@ R207 R207
static int use(int n)                       //@ R207 R207
{
    int r = 0;                              //@ R207
    if (n)   //@ R030
    {
        r = 1;
    }
    return r;
}
