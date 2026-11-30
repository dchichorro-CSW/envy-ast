/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_conditional_controlling.c
* Description: Non-compliant C case: conditional controlling.
********************************************************************************
*/

/* The first operand of `?:` is a CONTROLLING EXPRESSION, and three rules turn on that.

   This project read it as a C++ addition until 2026-09-17, so in C the node was asked
   nothing at all. Rule 10.1's table names the operand outright, so an enumeration
   used as that operand is non-compliant, and Rule 14.3 asks it of an invariant
   comparison in a C translation unit as well.

   Three rules follow from the one reading, and each is pinned here:

     R096 (10.1)  the operand is interpreted as a truth value, so it must be one;
     R029 (14.3)  it must not be invariant, by folding or by the operand's own range;
     R113 (11.11) a pointer must not be tested against null by being used as one.

   The switch condition and the left operand of && and || are NOT extended to C with
   them: the C++ rule names those and no MISRA C example does, so they stay where the
   evidence puts them. Evidence per operand, never one sweep. */

#include <stdint.h>

extern void sink(int32_t value);            //@ R088

enum mode
{
    MODE_A = 0,
    MODE_B = 1
};

void controlling_operands(int32_t count, uint16_t counter, enum mode m, const int32_t* p); //@ R088
void controlling_operands(int32_t count, uint16_t counter, enum mode m, const int32_t* p)
{
    /* Essentially signed where the table asks for Boolean. */
    sink(count ? 1 : 2);                    //@ R096

    /* An enumeration, which MISRA gives as its own non-compliant example. */
    sink(m ? 1 : 2);                        //@ R096

    /* Invariant by folding: the answer is fixed before the program runs. */
    sink(1 ? 3 : 4);                    //@ R029 R051 R096

    /* Invariant by the operand's range, which is MISRA's own example shape: an
       unsigned value is never below zero. */
    sink((counter < 0u) ? 5 : 6);           //@ R029

    /* A pointer used as a truth value, which is Rule 11.11 rather than 10.1 -- the
       essential type model excludes pointers altogether. */
    sink(p ? 7 : 8);                        //@ R113
}
