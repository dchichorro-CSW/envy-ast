/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_shift_widened.c
* Description: Compliant case for MISRA C:2025 Rule 12.2 (R044).
********************************************************************************
*/

/* R044 compliant: casting the byte to a wider type before shifting makes the
   shift amount lie within the widened operand — the recommended fix. */
static unsigned long widen_byte(unsigned char b); //@ R207 R207
static unsigned long widen_byte(unsigned char b) //@ R207 R207
{
    return (unsigned long)b << 16;
}
