/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.6 (R001).
********************************************************************************
*/

/* R001 non-compliant: the body of a 'for' loop must be a brace-enclosed block. */
static int total(int n);                    //@ R207 R207
static int total(int n)                     //@ R207 R207
{
    int s = 0;                              //@ R207
    for (int i = 0; i < n; i = i + 1) s = s + i; //@ R001 R207
    return s;
}
