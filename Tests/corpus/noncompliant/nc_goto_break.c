/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_goto_break.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.1 (R002).
********************************************************************************
*/

/* R002 non-compliant: goto used to break out of nested loops. */
static int find_pair(int n);                //@ R207 R207
static int find_pair(int n)                 //@ R207 R207
{
    int i = 0;                              //@ R207
    int j = 0;                              //@ R207
    for (i = 0; i < n; i = i + 1)
    {
        for (j = 0; j < n; j = j + 1)
        {
            if (i * j > n)   //@ R114
            {
                goto found; //@ R002
            }
        }
    }
found:
    return i + j;
}
