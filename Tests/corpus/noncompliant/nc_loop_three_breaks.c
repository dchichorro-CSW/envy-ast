/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_loop_three_breaks.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.4 (R005).
********************************************************************************
*/

/* R005 non-compliant: three breaks terminate the same loop. */
static int search(int n);                   //@ R207 R207
static int search(int n)                    //@ R207 R207
{
    int found = -1;                         //@ R207
    int i = 0;                              //@ R207
    while (i < n) //@ R005
    {
        if (i == 3)
        {
            found = 3;
            break;
        }
        if (i == 5)
        {
            found = 5;
            break;
        }
        if (i == 7)
        {
            found = 7;
            break;
        }
        i = i + 1;
    }
    return found;
}
