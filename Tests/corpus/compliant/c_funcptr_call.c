/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_funcptr_call.c
* Description: Compliant case for MISRA C:2025 Rule 17.12 (R025).
********************************************************************************
*/

/* R025 compliant: functions are only ever called, never used as values. */
static void step_one(void);
static void step_one(void) {}
static void step_two(void);
static void step_two(void) {}
static void pipeline(void);
static void pipeline(void)
{
    step_one();
    step_two();
}
