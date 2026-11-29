/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stdlib_signal.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.5 (R152).
********************************************************************************
*/

/* R152 non-compliant: includes and uses the signal handling facility, which
   Rule 21.5 forbids. */
#include <signal.h>          //@ R152

static void on_signal(int number)           //@ R207
{
    (void)number;
}

static void install_handler(void);
static void install_handler(void)
{
    (void)signal(2, &on_signal);   //@ R152
}

static void trigger_signal(void);
static void trigger_signal(void)
{
    (void)raise(2);                //@ R152
}
