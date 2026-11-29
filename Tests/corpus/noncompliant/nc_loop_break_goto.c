/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_loop_break_goto.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.4 (R005).
********************************************************************************
*/

/* R005 non-compliant: a loop left by both a break and a goto. */
static int walk(int n);                     //@ R207 R207
static int walk(int n)                      //@ R207 R207
{
    int r = 0;                              //@ R207
    int i = 0;                              //@ R207
    for (i = 0; i < n; i = i + 1) //@ R005
    {
        if (i == 2)
        {
            break;
        }
        if (i == 4)
        {
            goto done; //@ R002
        }
    }
done:
    r = i;
    return r;
}
