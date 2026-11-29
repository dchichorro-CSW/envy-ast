/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_invariant_range.c
* Description: Compliant case for MISRA C:2025 Rule 14.3 (R029).
********************************************************************************
*/

/* R029 (Rule 14.3) — comparisons a type's range does not decide, and the one conversion
   that makes range reasoning unsound.

   The last case is why the detector checks the conversion as well as the range. A comparison
   applies the usual arithmetic conversions before comparing, and a signed operand converted
   to an unsigned common type does not keep a contiguous range: int8_t's [-128, 127] becomes
   the values 0 to 127 together with the top 128 values of unsigned int, which no interval
   describes. Reasoning about it as an interval would report a comparison that is genuinely
   decided at run time. */

#include <stdint.h>

extern void use_uint16(uint16_t value);     //@ R088
extern void use_int8(int8_t value);         //@ R088

void range_undecided(uint16_t counter, int8_t small); //@ R088
void range_undecided(uint16_t counter, int8_t small)
{
    /* Ten is inside uint16_t's range, so either answer is possible. */
    if (counter < 10u)
    {
        use_uint16(counter);
    }

    /* The boundary value itself is reachable. */
    if (counter == 0u)
    {
        use_uint16(counter);
    }

    if (small > -128)           /* false at the minimum, true above it: not invariant */
    {
        use_int8(small);
    }

    /* A signed operand against an unsigned constant: the conversion breaks the interval,
       and the detector declines rather than reasoning about a range that is not one. */
    if (small < 10u)                        //@ R099
    {
        use_int8(small);
    }
}
