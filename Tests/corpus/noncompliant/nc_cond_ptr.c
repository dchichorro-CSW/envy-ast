/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_cond_ptr.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.4 (R030).
********************************************************************************
*/

/* R030 non-compliant: a pointer used directly as a while condition. */
static void walk(int *p);                   //@ R207
static void walk(int *p)                    //@ R207
{
    int *q = p;   //@ R086 R207
    while (q)   //@ R030 R113
    {
        q = 0;   //@ R111
    }
}
