/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_assign_argument_return.c
* Description: Non-compliant case for MISRA C:2025 Rules 10.3 and 10.6 (R098, R101).
********************************************************************************
*/

/* R098 (Rule 10.3) / R101 (Rule 10.6) — passing an argument and returning a value are
   assignments, which this project judged for neither until 2026-09-17.

   Rule 10.3's amplification says the rule covers "assignment as defined in the Glossary",
   and MISRA does not leave that to be inferred: its own non-compliant list for the rule
   carries two CALLS and a RETURN rather than three assignment statements, and Rule 10.6's
   amplification says outright that it covers the same assigning operations — its only
   non-compliant example being a call. And the note beside MISRA's Rule 21.13 example says
   in as many words that the int casts written there are required to comply with Rule 10.3,
   which is a third place in the standard saying that a parameter is a destination.

   Every line below is one of those shapes. c_assign_argument_return.c holds the three
   contexts where there is no destination type to compare against, and each of them is a
   fact about the language rather than a convenience. */

#include <stdint.h>

extern void take_unsigned(uint32_t value);  //@ R088
extern void take_narrow(uint16_t value);    //@ R088
extern void take_signed(int32_t value);     //@ R088

uint8_t narrow_return(uint16_t wide);       //@ R088
uint8_t narrow_return(uint16_t wide)
{
    /* MISRA's own non-compliant example for Rule 10.3, written as a function rather
       than as an assignment because a return IS one. */
    return wide;                            //@ R098
}

void argument_categories(int32_t counted, uint32_t wide, uint16_t narrow); //@ R088
void argument_categories(int32_t counted, uint32_t wide, uint16_t narrow)
{
    /* Signed into an unsigned parameter: a category change, and MISRA's own example. */
    take_unsigned(counted);                 //@ R098

    /* And the narrowing one beside it in the same list. */
    take_narrow(wide);                      //@ R098

    /* Rule 10.6's own non-compliant example: a composite evaluated at sixteen bits and
       widened as it is passed. */
    take_unsigned(narrow + narrow);         //@ R101

    /* A truth value where a number is declared. */
    take_signed(counted > 0);               //@ R098

    (void) narrow_return(narrow);
}
