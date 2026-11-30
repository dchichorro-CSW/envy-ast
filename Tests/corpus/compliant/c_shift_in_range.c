/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_shift_in_range.c
* Description: Compliant case for MISRA C:2025 Rule 12.2 (R044).
********************************************************************************
*/

/* R044 compliant: each shift amount is within the width of its left operand. The two
   shifts are kept apart so that a narrow arithmetic expression is never combined with
   a wider one — that is Rule 10.7's concern rather than this fixture's. */
static unsigned char shift_byte(unsigned char b); //@ R207 R207
static unsigned char shift_byte(unsigned char b) //@ R207 R207
{
    return (unsigned char)(b << 7);
}

static unsigned int shift_word(unsigned int x); //@ R207 R207
static unsigned int shift_word(unsigned int x) //@ R207 R207
{
    return x << 31;
}
