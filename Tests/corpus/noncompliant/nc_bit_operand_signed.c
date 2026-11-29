/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_bit_operand_signed.c
* Description: Non-compliant case for MISRA C:2025 Rule 10.1 (R096).
********************************************************************************
*/

/* R096 (Rule 10.1) — rationales 6, 7 and 8 of the rule's table, whose SIGNED half this
   project had no clause for at all.

   A shift or bitwise operator works on a bit pattern, and the pattern a signed value has
   is the implementation's choice rather than the language's: where the sign bit sits,
   what a right shift brings in, what an overflow does. Unary minus is the mirror image —
   whether `-u8a` comes out negative or a very large positive value depends on how wide
   the implementation makes int.

   Every line below is one of MISRA's own non-compliant examples for this rule, and the
   commonest spelling of each in real C is the unsuffixed constant: `0x0F` is essentially
   signed and `0x0FU` is not, which is the whole of the difference.

   c_bit_operand_signed.c holds the forms that stay silent, and exception 1 is the one
   that matters there. */

#include <stdint.h>

extern void sink(uint32_t value);           //@ R088

void bit_operands(int8_t small, uint8_t narrow, uint32_t wide);     //@ R088
void bit_operands(int8_t small, uint8_t narrow, uint32_t wide)
{
    int16_t middle  = 0;
    uint8_t byte    = 0U;
    int8_t  reduced = 0;
    uint32_t total  = 0U;

    /* Rationale 6, and MISRA's own example: both operands of the bitwise operator are
       essentially signed. */
    reduced = (int8_t) (small & 2);          //@ R096 R096

    /* Rationale 6 again, on a shift's LEFT operand. */
    middle = (int16_t) (50 << 3U);          //@ R096

    /* Rationale 7: the shift magnitude is essentially signed and is not a constant
       expression, so exception 1 has nothing to apply to. */
    byte = (uint8_t) (narrow << small);     //@ R096

    /* Rationale 7 with a constant, which exception 1 covers only when it is
       NON-NEGATIVE. This one is not. */
    byte = (uint8_t) (narrow << -1);        //@ R044 R096

    /* Rationale 8: unary minus applied to an essentially unsigned operand. */
    byte = (uint8_t) (-narrow);             //@ R096

    /* Rationale 6 covers the bitwise complement too. Rule 10.8 speaks as well, the
       complement being a composite expression cast to a different category. */
    total = (uint32_t) (~small);            //@ R096 R103

    sink((uint32_t) byte + (uint32_t) (uint16_t) middle + total + wide
         + (uint32_t) (uint8_t) reduced);
}
