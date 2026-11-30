/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_param_assign.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.8 (R021).
********************************************************************************
*/

/* R021 non-compliant: a parameter is assigned a new value. */
static int normalize(int x);                //@ R207 R207
static int normalize(int x)                 //@ R207 R207
{
    if (x < 0)
    {
        x = 0; //@ R021
    }
    return x;
}
