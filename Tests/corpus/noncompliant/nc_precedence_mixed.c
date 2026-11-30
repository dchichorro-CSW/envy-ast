/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_precedence_mixed.c
* Description: Non-compliant case for MISRA C:2025 Rule 12.1 (R114).
********************************************************************************
*/

/* R114 non-compliant: operators of different precedence combined without
   parentheses to say which grouping was meant. Each of these is the standard's own
   shape — an operand that binds more tightly than the operator around it, and whose
   own precedence is below that of a cast.

   The bitwise operators binding more loosely than the comparisons is the classic
   trap and the reason the rule exists. */
static int classify(int a, int b, int c, unsigned flags, unsigned mask); //@ R207 R207 R207 R207 R207 R207
static int classify(int a, int b, int c, unsigned flags, unsigned mask) //@ R207 R207 R207 R207 R207 R207
{
    int total = 0;                          //@ R207

    /* Both operands of the shift are essentially signed, which Rule 10.1 forbids for
       a bit-pattern operator: the left by rationale 6, the right by rationale 7. The
       right is not a constant expression, so the exception that permits `u8a << 1` has
       nothing to apply to. */
    total += a << b + c;            //@ R096 R096 R114
    /* The classic trap: '&' binds more loosely than '!=', so this parses as
       'flags & (mask != 0U)'. The essential type model objects to the same line
       from its own direction — the right operand of '&' is essentially Boolean,
       which is exactly the symptom of the mis-grouping. */
    total += (int)(flags & mask != 0U);   //@ R096 R099 R103 R114
    total += a == b ? a : a - b;    //@ R114 R114
    total += a + b * c;             //@ R114

    return total;
}
