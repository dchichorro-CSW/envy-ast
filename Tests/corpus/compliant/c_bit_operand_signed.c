/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_bit_operand_signed.c
* Description: Compliant case for MISRA C:2025 Rule 10.1 (R096).
********************************************************************************
*/

/* R096 (Rule 10.1) — the shift and bitwise forms rationales 6, 7 and 8 leave alone, and
   the exception that is the whole reason this clause needed care.

   Rationales 6 and 7 OVERLAP on a shift's right operand, which both of them name, and
   MISRA's exception 1 carves out of that overlap: a NON-NEGATIVE INTEGER CONSTANT
   EXPRESSION of essentially signed type may be a shift magnitude. So `u8a << 1` is
   compliant and `u8a << -1` is not, and the value is the whole of the difference.

   Bolting the exception onto the clause as a whole would excuse `s8a & 2`, which MISRA
   gives as non-compliant; leaving it off would report the last four lines here, which
   are the ordinary way a mask or a bit position is written. It belongs to one operand of
   one operator and nowhere else.

   nc_bit_operand_signed.c holds the shapes that are findings. */

#include <stdint.h>

extern void sink(uint32_t value);           //@ R088

void bit_operands_compliant(uint8_t narrow, uint32_t wide, uint32_t place);  //@ R088
void bit_operands_compliant(uint8_t narrow, uint32_t wide, uint32_t place)
{
    uint8_t  byte  = 0U;
    uint32_t total = 0U;

    /* Both operands essentially unsigned: the suffix is what says so. */
    byte = narrow & 0x0FU;

    total = wide | 0x80000000U;

    total = wide ^ 0x00FF00FFU;

    /* The magnitude is a variable of unsigned type, so no exception is needed. */
    total = wide >> place;

    /* And the complement of an unsigned operand. */
    total = ~wide;

    /* Exception 1, four ways: a plain decimal constant, a hexadecimal one, a constant
       EXPRESSION, and zero. Each is essentially signed and each is non-negative, which
       is what the exception asks and all that it asks. */
    total = wide << 1;

    total = wide << 0x10;

    total = wide << (2 + 3);

    total = wide << 0;

    sink(total + (uint32_t) byte);
}
