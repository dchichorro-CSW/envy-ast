/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_goto_cleanup.c
* Description: Non-compliant case for MISRA C:2025 Rule 15.1 (R002).
********************************************************************************
*/

/* R002 non-compliant: a forward goto to a cleanup label. */
static int scale(int n, int factor);        //@ R207 R207 R207
static int scale(int n, int factor)         //@ R207 R207 R207
{
    int result = 0;                         //@ R207
    if (factor == 0)
    {
        goto done; //@ R002
    }
    result = n * factor;
done:
    return result;
}
