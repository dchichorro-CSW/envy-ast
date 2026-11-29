/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_internal_var_static.c
* Description: Compliant case for MISRA C:2025 Rule 8.8 (R036).
********************************************************************************
*/

/* R036 compliant: every declaration of the internal-linkage object uses static. */
static int counter;                         //@ R207
static int counter = 0;                     //@ R207

static int read_counter(void);              //@ R207
static int read_counter(void)               //@ R207
{
    return counter;
}
