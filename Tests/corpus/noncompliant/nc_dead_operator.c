/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_dead_operator.c
* Description: Non-compliant case for MISRA C:2025 Rule 2.2 (R052).
********************************************************************************
*/

/* R052 (Rule 2.2) — an operation whose result is discarded, sitting on top of a
   sub-expression that does something.

   These are the shapes the rule is really about and the ones every example in MISRA's own
   file for this guideline is made of. Asking whether the whole *statement* is dead answers
   no to all of them: the volatile read has to happen, so the statement stays — and the
   operator built over it is still an operation whose removal would change nothing.

   c_dead_operator.c holds the shapes that must stay silent, and the volatile ones there are
   the reason this file exists in two halves. */

#include <stdint.h>

extern void use_int32(int32_t value);       //@ R088

void dead_operators(int32_t* p, volatile uint16_t* reg); //@ R088
void dead_operators(int32_t* p, volatile uint16_t* reg)
{
    int32_t a = 3;

    /* The cast is dead. The read of *reg is not, and the statement must stay for it. */
    (int64_t) *reg;         //@ R052

    /* Same shape with an arithmetic operator: the shift computes a value nobody wants. */
    *reg >> 3;              //@ R052

    /* Nothing volatile here, so the dereference itself is the dead operation. */
    *p;                     //@ R052

    /* '==' where '=' was meant — the comparison's answer is discarded. */
    a == 3;                 //@ R052

    use_int32(a);
}
