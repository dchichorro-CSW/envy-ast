/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_reserved_underscore_inside.c
* Description: Compliant case for MISRA C:2025 Rule 5.10 (R072).
********************************************************************************
*/

/* R072 (Rule 5.10) compliant: names with an underscore that do not BEGIN with one --
   trailing, inner, doubled inside -- at every scope the underscore case now reaches: a
   member, a parameter, a local, a block-scope tag, an enumeration constant and a label.
   Only a name beginning with an underscore is the guideline's. The goto is Rule 15.1's
   (R002), which advises against the statement; it gives the label the jump Rule 2.6 asks
   of it. */
#include <stdint.h>

struct record_
{
    uint32_t length_;
    uint32_t inner_name;
};

static uint32_t inside(uint32_t value_, const struct record_ *r);
static uint32_t inside(uint32_t value_, const struct record_ *r)
{
    uint32_t count__total = value_;
    struct pair_t
    {
        uint32_t first_;
    } pair = { 1U };
    enum { state_ready = 2 } state = state_ready;

    if (count__total > 0U)
    {
        goto done_;                         //@ R002
    }
    count__total = 1U;
done_:
    return count__total + r->length_ + r->inner_name + pair.first_ + (uint32_t)state;
}
