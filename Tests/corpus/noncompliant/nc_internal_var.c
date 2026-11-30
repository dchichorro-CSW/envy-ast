/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_internal_var.c
* Description: Non-compliant case for MISRA C:2025 Rule 8.8 (R036).
********************************************************************************
*/

/* R036 non-compliant: 'counter' has internal linkage (from the static
   definition), but this redeclaration omits static and writes extern. */
static int counter = 0;                     //@ R207
extern int counter;   //@ R036 R207

static int read_counter(void);              //@ R207
static int read_counter(void)               //@ R207
{
    return counter;
}
