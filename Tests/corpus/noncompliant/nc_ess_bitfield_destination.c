/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ess_bitfield_destination.c
* Description: Non-compliant case for MISRA C:2025 Rules 10.3 and 10.6 (R098, R101).
********************************************************************************
*/

/* R098 (10.3) and R101 (10.6) with a bit-field as the *destination*.

   The companion to c_ess_bitfield_destination.c. Measuring the destination at the width
   Appendix D.4 gives it must not switch these rules off: a value wider than the field still
   narrows, and a composite narrower than the field is still widened by the assignment. Both
   directions have to keep working, because an earlier fix moved the width the check compares
   against.

   Note the second half: a *narrowing* assignment into a bit-field was silently missed
   before the fix, because the destination read as 32 bits wide. Those markers are the
   half of the defect that produced no finding at all. */

#include <stdint.h>

typedef struct
{
    uint32_t sdi     : 2;
    uint32_t label   : 8;
    uint32_t counter : 12;
} word_t;

static void widen(word_t* out, uint8_t small);
static void widen(word_t* out, uint8_t small)
{
    /* An 8-bit composite assigned to a 12-bit field, which is essentially uint16_t:
       the addition happens at 8 bits and any wrap has already occurred by the time the
       value reaches the wider destination. Written without a cast on purpose — casting
       it would be Rule 10.8's business (R103) rather than 10.6's. */
    out->counter = small + small;                   //@ R101
}

static void narrow(word_t* out, uint16_t medium, uint32_t wide);
static void narrow(word_t* out, uint16_t medium, uint32_t wide)
{
    /* uint16_t into a 2-bit field, which is essentially uint8_t. */
    out->sdi = medium;                  //@ R098

    /* uint16_t into an 8-bit field: still a narrowing assignment. */
    out->label = medium;                //@ R098

    /* uint32_t into a 12-bit field, which is essentially uint16_t. */
    out->counter = wide;                //@ R098
}
