/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_enum_named_by_object.c
* Description: Compliant case for MISRA C:2025 Rules 10.4 and 10.1 (R099, R096).
********************************************************************************
*/

/* R099 (Rule 10.4) / R096 (Rule 10.1) — an enumeration with no tag and no typedef name
   that is nevertheless a NAMED enumerated type, because it is used in the definition of
   an object.

   Appendix D.5 gives three ways an enumerated type is named: a tag, a typedef name, or
   use in the definition of an object, a function or a type. This project read only the
   first two until 2026-09-16, which put the two halves of the essential type model in
   disagreement: the OBJECT's type answered "enumeration" while the ENUMERATOR answered
   "signed", so comparing one against the other was reported as mixing two categories.
   One type on both sides, and the finding was false.

   The comparison below is the one that was wrongly reported. It is here so that it stays
   silent, permanently — the corpus is where a fixed false positive goes to be checked
   for the rest of the product's life.

   A truly anonymous enumeration — no tag, no typedef, not embedded in a declarator —
   still takes its standard type, and nc_essential_enum.c is where that stays pinned. It
   cannot be written here, because such a type can never be named again and so cannot be
   compared against anything. */

#include <stdint.h>

extern void sink(int32_t value);            //@ R088

/* Tagless and typedef-less, but the declarator makes it named. */
enum
{
    MODE_IDLE = 1,
    MODE_RUN  = 2
} g_mode;                                   //@ R042

/* The ordinary spelling, for contrast: a tag names it outright. */
enum tagged_mode
{
    TAGGED_IDLE = 1,
    TAGGED_RUN  = 2
};

void compare_enumerations(void);            //@ R088
void compare_enumerations(void)
{
    enum tagged_mode tagged = TAGGED_IDLE;

    /* Both operands have the same essential enumerated type. */
    if (g_mode == MODE_IDLE)
    {
        sink(1);
    }

    if (tagged == TAGGED_IDLE)
    {
        sink(2);
    }
}
