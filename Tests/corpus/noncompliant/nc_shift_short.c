/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_shift_short.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.2 (R044).
********************************************************************************
*/

/* R044 non-compliant: a 16-bit value shifted by 20 exceeds its essential type. */
static unsigned widen(unsigned short s);    //@ R207 R207
static unsigned widen(unsigned short s)     //@ R207 R207
{
    /* And Rule 10.6: the shift happens at the short's own sixteen bits, and the
       composite is then widened to the function's return type. */
    return s << 20;   //@ R044 R101
}
