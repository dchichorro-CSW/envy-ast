/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ess_dereferenced_value.c
* Description: Non-compliant case for MISRA C:2025 Rules 10.3, 10.4 and 10.6 (R098, R099, R101).
********************************************************************************
*/

/* R098/R099/R101 non-compliant: a dereferenced value has an essential type like any
   other. The model used to take a unary operator's category from its operand, which is
   right for unary +, - and ~ within their own categories (Appendix D.7.5-D.7.7) and
   wrong for everything else: a dereference produces a different object, so `*p` was
   taking the *pointer's* category, which the model does not classify at all. Chapter 10
   was therefore blind to every dereferenced value.

   The compliant forms sit beside each breach. */

typedef unsigned char uint8_t;   //@ R072
typedef unsigned int  uint32_t;   //@ R072

static uint32_t combine(const uint8_t* p, const uint32_t* q, uint32_t u);
static uint32_t combine(const uint8_t* p, const uint32_t* q, uint32_t u)
{
    uint32_t n = 0U;
    uint8_t  b = 0U;

    /* An 8-bit unsigned value added to a signed constant mixes categories (10.4), and
       what the sum then IS is Appendix D.7.9's fifth clause: where the operands are
       neither both signed nor both unsigned the result is the STANDARD type, which here
       is a signed int. So the value assigned changes category (10.3) rather than being
       a narrow composite widened on assignment (10.6) -- this line read as the latter
       until 2026-09-17, because the model absorbed the mixed pair into "unsigned"
       instead of answering with the type the conversions actually produce. */
    n = *p + 1;                     //@ R098 R099

    /* Same width mismatch without the category one. */
    n = *p + 1U;                    //@ R101

    /* A 32-bit value into an 8-bit object truncates (10.3). */
    b = *q;                         //@ R098

    /* Compliant: same width, same category. */
    b = *p;
    n = *q + u;

    return n + (uint32_t)b;
}
