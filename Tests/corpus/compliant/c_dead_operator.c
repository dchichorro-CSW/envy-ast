/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_dead_operator.c
* Description: Compliant case for MISRA C:2025 Rule 2.2 (R052).
********************************************************************************
*/

/* R052 (Rule 2.2) — the shapes that look like a discarded operator and are not one.

   Three of them are the reason the detector cannot simply report every expression statement
   whose value is unused:

     - a dereference whose result is volatile IS the hardware access, so striking it out
       removes the read. That is different from an operator merely built over a volatile
       operand, which nc_dead_operator.c holds;
     - '&&' and '||' are control flow rather than value computation. musl joins a sequence
       of calls with '&&' and discards the result, and removing the operator would run code
       that was conditional;
     - a cast to void is the rule's own exception: it states that the value is deliberately
       unused, and the cast is then not dead itself. */

#include <stdint.h>

extern int32_t first(void);                 //@ R088
extern int32_t second(void);                //@ R088

void live_operators(int32_t* p, volatile uint16_t* reg); //@ R088
void live_operators(int32_t* p, volatile uint16_t* reg)
{
    /* The rule's first exception, stated outright. */
    (void) *reg;

    /* The dereference is the register read; nothing here is removable. */
    *reg;

    /* The increment is the point of the statement. */
    (*p)++;

    /* Short-circuit evaluation: the second call happens only if the first succeeds. */
    (void) (first() && second());           //@ R096 R096

    /* An assignment does something, and whether what it does matters is a question
       about later reads rather than about this statement. */
    *p = first();
}
