/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_cond_logical.c
* Description: Compliant case for MISRA C:2025 Rule 14.4 (R030).
********************************************************************************
*/

/* R030 compliant: a logical-and result is essentially Boolean, even though one
   operand is a plain integer. */
static int scan(int n, int ok);             //@ R207 R207 R207
static int scan(int n, int ok)              //@ R207 R207 R207
{
    int i = 0;                              //@ R207
    while ((i < n) && (ok != 0))
    {
        i = i + 1;
    }
    return i;
}
