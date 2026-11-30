/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_essential_width.c
* Description: Compliant case for MISRA C:2025 Rules 10.3 and 10.6 (R098, R101).
********************************************************************************
*/

/* R098 (Rule 10.3) / R101 (Rule 10.6) — the shapes Appendix D.7 gives an essential
   WIDTH that is not the standard type's, every one of which this model used to report.

   The thread they share is the one this project has now paid for three times over: the
   CATEGORY was right in each case and only the width was wrong. Appendix D exists
   because C's own type of an expression is not what the expression means — an unsigned
   char plus an unsigned char has standard type int — so a model that reads the standard
   type back in at the last step has undone itself.

   D.6.2.2 — an enumeration constant of an ANONYMOUS enumeration is the signed type of
   lowest rank that represents its value. The appendix gives its own worked example, in
   which three constants of one such enumeration have three different essential types.

   D.7.2 — the comma operator yields the RIGHT operand's type, which the category half
   of this model already said.

   D.7.4 — a shift whose left operand is essentially unsigned carries that operand's
   type. Where it is not unsigned the essential type is the standard type instead, which
   is the clause that keeps `1 << n` from reading as a composite widened on assignment.

   D.7.5 and D.7.7 — the bitwise complement and unary minus take the rank of the RESULT
   where their operand is an integer constant expression, not the rank of the operand.

   D.7.8 — where the second and third operands of a conditional share an essential type
   the result has it.

   D.7.9.3a and 4a — an integer constant expression takes the rank of its result, read in
   its own essential category: 255 needs one byte as an unsigned quantity and two as a
   signed one, and it is the unsigned reading these operands ask for.

   nc_essential_width.c holds the other side of every one of these. */

#include <stdint.h>

extern void sink(uint32_t value);           //@ R088

/* Appendix D.6.2.2's own shape: a set of related constants, no tag, no typedef name and
   no object defined with it. */
enum
{
    STEP_ONE   = 1,
    STEP_SMALL = 64
};

void essential_widths_compliant(uint8_t narrow, uint8_t other, uint8_t flag);  //@ R088
void essential_widths_compliant(uint8_t narrow, uint8_t other, uint8_t flag)
{
    int8_t   small  = 0;
    uint8_t  byte   = 0U;
    uint16_t medium = 0U;
    int32_t  wide   = 0;

    /* D.6.2.2: the constant represents one, so its essential type is the signed type of
       lowest rank -- not the int the language types every enumeration constant. */
    small = STEP_ONE;

    /* The same constant inside a composite. D.7.9.3b takes the operand of highest rank,
       and both of these are eight bits. */
    small = (int8_t) (STEP_ONE + small);

    /* D.7.8: both arms are eight bits and essentially unsigned, so the conditional is
       too. The int the usual arithmetic conversions produce is not its essential type. */
    byte = (flag != 0U) ? narrow : other;

    /* D.7.9.4a: an integer constant expression whose operands are both essentially
       unsigned, so the essential type is the unsigned type of lowest rank that holds the
       result. Five needs one byte. */
    byte = (uint16_t) 2U + (uint16_t) 3U;

    /* And the shape that says the rank must be read as UNSIGNED: 255 fits an unsigned
       char exactly, and only a signed reading of it would want a second byte. */
    byte = (uint8_t) 0xF0U | (uint8_t) 0x0FU;

    /* One rank up, for the same reason. */
    medium = (uint16_t) 40000U + (uint16_t) 20000U;

    /* D.7.4: the left operand IS essentially unsigned here, so the shift carries its
       type -- eight bits -- and storing that in an eight-bit object widens nothing.
       nc_essential_width.c has the other half of the clause, where a signed left
       operand gives the shift the standard type instead. */
    byte = narrow << 1U;

    /* D.7.7.1a: as a signed quantity the operand needs two bytes and the whole
       expression needs one, and it is the expression the appendix asks about. */
    small = -128;

    sink((uint32_t) byte + (uint32_t) medium + (uint32_t) (uint8_t) small
         + (uint32_t) wide + (uint32_t) STEP_SMALL);
}
