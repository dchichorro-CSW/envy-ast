/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_noreturn_eventloop.c
* Description: Compliant case for MISRA C:2025 Rule 17.9 (R022).
********************************************************************************
*/

/* R022 compliant: an unconditional loop means control never returns. */
static _Noreturn void event_loop(int *flag); //@ R207
static _Noreturn void event_loop(int *flag) //@ R207
{
    for (;;)
    {
        *flag = *flag + 1;
    }
}
