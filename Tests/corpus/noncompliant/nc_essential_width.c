/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_essential_width.c
* Description: Non-compliant case for MISRA C:2025 Rule 10.3 (R098).
********************************************************************************
*/

/* R098 (Rule 10.3) — the other side of c_essential_width.c: the constants Rule 10.3's
   first exception does NOT cover, and the composites whose result is wider than the
   operands they are written from.

   The exception has three conditions and this project was checking one of them. It
   permits an essentially SIGNED INTEGER CONSTANT EXPRESSION, of a rank no greater than
   signed int, whose VALUE the destination can represent. A detector that asks only about
   the value:

     * reads the constant AFTER the conversion the rule exists to question, so a negative
       one arrives as the large unsigned value it would become and looks representable;
     * lets a long-suffixed constant through, though the rank is what the exception
       names;
     * measures a bit-field destination at the width of the storage unit it was declared
       in rather than at the width Appendix D.4 gives it.

   The last two lines are Appendix D.7.9.4a in the direction that ADDS a finding: an
   integer constant expression takes the rank of its result, and where the result does
   not fit the destination the assignment narrows. Its neighbour, whose top level is a
   cast, is none of Appendix D.7's operators at all and keeps the type the cast states. */

#include <stdint.h>

extern void sink(uint32_t value);           //@ R088

struct control
{
    uint32_t field : 4;
};

void essential_widths(struct control* control);     //@ R088
void essential_widths(struct control* control)
{
    uint8_t  byte   = 0U;
    uint16_t medium = 0U;

    /* The value is minus one, which no unsigned object represents. */
    byte = 1 - 2;                           //@ R098

    /* Written directly, the same thing. */
    byte = -1;                              //@ R098

    /* The value fits and the rank does not, and the exception names both. */
    byte = 6L;                              //@ R098

    /* Appendix D.4 makes a four-bit field essentially an unsigned char, so three
       hundred is not representable in it however wide the storage unit is. */
    control->field = 300;                   //@ R098

    /* An integer constant expression whose result needs an unsigned int. */
    medium = (uint16_t) 50000U + (uint16_t) 50000U;     //@ R098

    /* The top level is a cast, so this is none of the expressions Appendix D.7 lists
       and its essential type is the one the cast states. */
    byte = (uint16_t) (2U + 3U);            //@ R098

    /* Appendix D.7.4's second half, and the reason it is worth having: the left operand
       is essentially signed, so the shift has the STANDARD type and is performed in int.
       Rule 10.6 therefore has nothing to say about storing it in an int -- the finding
       here is Rule 10.1's, on the signed operand of a bit-pattern operator. */
    sink((uint32_t) (1 << 4));              //@ R096

    sink((uint32_t) byte + (uint32_t) medium + control->field);
}
