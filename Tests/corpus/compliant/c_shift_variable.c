/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_shift_variable.c
* Description: Compliant case for MISRA C:2025 Rule 12.2 (R044).
********************************************************************************
*/

/* R044 compliant here: the shift amount is not a constant, so it cannot be checked
   statically and is left to review (12.2 is decidable only for constant amounts). */
static unsigned shift_by(unsigned x, unsigned n); //@ R207 R207 R207
static unsigned shift_by(unsigned x, unsigned n) //@ R207 R207 R207
{
    return x << n;
}
