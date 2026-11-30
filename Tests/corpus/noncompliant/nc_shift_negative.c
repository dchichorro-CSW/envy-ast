/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_shift_negative.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.2 (R044).
********************************************************************************
*/

/* R044 non-compliant: a negative shift amount is undefined. */
static unsigned backwards(unsigned x);      //@ R207 R207
static unsigned backwards(unsigned x)       //@ R207 R207
{
    /* MISRA gives this shape twice: Rule 12.2 for shifting by more than the width,
       and Rule 10.1 rationale 7 for a signed magnitude -- whose exception covers a
       NON-NEGATIVE constant expression only, which is the whole difference between
       `u8a << 1` and `u8a << -1`. */
    return x >> (2 - 5);   //@ R044 R096
}
