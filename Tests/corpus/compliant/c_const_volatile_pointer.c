/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_const_volatile_pointer.c
* Description: Compliant case for MISRA C:2025 Rule 8.14 (R031).
********************************************************************************
*/

/* R031 compliant: const- and volatile-qualified pointers are fine; only restrict
   is banned by 8.14, so R031 must distinguish restrict from the other qualifiers. */
static int read_reg(const volatile int *reg, const int *const fixed); //@ R207 R207 R207
static int read_reg(const volatile int *reg, const int *const fixed) //@ R207 R207 R207
{
    return *reg + *fixed;
}
