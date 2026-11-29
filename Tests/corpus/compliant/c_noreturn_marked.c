/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_noreturn_marked.c
* Description: Compliant case for MISRA C:2025 Rule 17.11 (R024).
********************************************************************************
*/

/* R024 compliant: a never-returning loop function is declared _Noreturn.
   Uses for(;;) rather than while(1): the latter's '1' is not essentially
   Boolean and would (correctly) trip R030 (14.4). */
static _Noreturn void run_loop(void);
static _Noreturn void run_loop(void)
{
    for (;;)
    {
    }
}
