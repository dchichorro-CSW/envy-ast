/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_enum_across_types.c
* Description: Non-compliant case for MISRA C:2025 Rule 10.4 (R099).
********************************************************************************
*/

/* R099 (Rule 10.4) — two operands that are both enumerations, but not the SAME
   enumeration.

   Appendix D.5 gives every named enumerated type its own essential type, distinct from
   every other. The model's single Enum category cannot express that, so until 2026-09-16
   comparing two different enumerations looked like comparing a category with itself and
   the rule was silent. Both directions are non-compliant, and one of the embedded
   reference builds turned out to contain three real instances: an event code
   with a channel index subtracted from it, which works only because the enumerators
   happen to be laid out consecutively.

   Both spellings are here, because embedded C uses the second far more: a tag, and a
   typedef over a tagless enumeration.

   c_enum_named_by_object.c holds the shapes that must stay silent. */

#include <stdint.h>

extern void sink(int32_t value);            //@ R088

enum channel
{
    CHANNEL_A = 0,
    CHANNEL_B = 1
};

typedef enum
{
    EVENT_IDLE  = 0,
    EVENT_FAULT = 1
} event_t;

void mix_enumerations(enum channel ch, event_t ev);     //@ R088
void mix_enumerations(enum channel ch, event_t ev)
{
    /* A comparison across two enumerated types. */
    if ((int32_t) ch == (int32_t) ev)
    {
        sink(0);
    }

    if (ch == CHANNEL_A)                    /* compliant: one enumeration throughout */
    {
        sink(1);
    }

    /* The shape that firmware writes: arithmetic on an event code using an
       index that belongs to a different enumeration entirely. */
    sink((int32_t) (EVENT_FAULT - CHANNEL_B)); //@ R096 R096 R099

    /* And the relational form. */
    if (ev > CHANNEL_A)                     //@ R099
    {
        sink(2);
    }
}
