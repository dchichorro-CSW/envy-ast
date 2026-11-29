/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_counter_body.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 non-compliant: the loop counter is also modified in the body. */
static int scan(int n);                     //@ R207 R207
static int scan(int n)                      //@ R207 R207
{
    int total = 0;                          //@ R207
    int i;                                  //@ R207
    for (i = 0; i < n; i++)   //@ R028
    {
        total = total + i;
        i = i + 1;
    }
    return total;
}
