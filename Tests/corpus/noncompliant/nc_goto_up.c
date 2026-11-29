/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_goto_up.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.2 (R003).
********************************************************************************
*/

/* R003 non-compliant: goto jumps up to an earlier label. */
static int accumulate(int limit);           //@ R207 R207
static int accumulate(int limit)            //@ R207 R207
{
    int sum = 0;                            //@ R207
    int i = 0;                              //@ R207
top:
    sum = sum + i;
    i = i + 1;
    if (i < limit)
    {
        goto top; //@ R002 R003
    }
    return sum;
}
