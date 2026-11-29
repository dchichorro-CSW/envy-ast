/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_shift_byte.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.2 (R044).
********************************************************************************
*/

/* R044 non-compliant: a byte (8-bit essential type) shifted by 8 exceeds its
   width; cast it to a wider type before shifting. */
static unsigned combine(unsigned char hi, unsigned char lo); //@ R207 R207 R207
static unsigned combine(unsigned char hi, unsigned char lo) //@ R207 R207 R207
{
    /* The same line breaks Rule 10.6 as well, and for the reason Rule 12.2 is about:
       the shift is performed at the byte's own essential width, so the value returned
       is a composite evaluated at eight bits and widened to the function's unsigned. */
    return (hi << 8) | lo;   //@ R044 R101
}
