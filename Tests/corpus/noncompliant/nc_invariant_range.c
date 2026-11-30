/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_invariant_range.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/* R029 (Rule 14.3) — a controlling expression whose answer the operand's TYPE settles,
   whatever value it holds.

   None of these is reachable by constant folding, which is what the rest of this detector
   does: the operand is a parameter and its value is unknown. What is known is its range, and
   the range alone decides the comparison. Both shapes occur in real code as leftovers from a
   target where the types had different widths — musl tests an off_t against LONG_MAX, which
   is a live check where long is 32 bits and dead where it is 64.

   c_invariant_range.c holds the comparisons a range does not decide. */

#include <stdint.h>

extern void use_uint16(uint16_t value);     //@ R088
extern void use_int8(int8_t value);         //@ R088

void range_decided(uint16_t counter, int8_t small); //@ R088
void range_decided(uint16_t counter, int8_t small)
{
    /* An unsigned type is never below zero. */
    if (counter < 0u)                       //@ R029
    {
        use_uint16(counter);
    }

    /* A type cannot exceed its own maximum. */
    if (counter <= 0xffffu)                 //@ R029
    {
        use_uint16(counter);
    }

    /* int8_t stops at 127, so the loop condition never becomes false. */
    if (small < 130)                        //@ R029
    {
        use_int8(small);
    }
}
