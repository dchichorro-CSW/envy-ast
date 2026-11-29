/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unused_return2.c
* Description: Non-compliant case for MISRA C:2025 Rule 17.7 (R020).
********************************************************************************
*/

/* R020 non-compliant: discarding a non-void call result. */
static int next_id(void)                    //@ R207
{
    return 42;
}
static int process1(void);                  //@ R207
static int process1(void)                   //@ R207
{
    next_id(); //@ R020
    return 0;
}
