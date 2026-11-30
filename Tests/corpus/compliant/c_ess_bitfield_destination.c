/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ess_bitfield_destination.c
* Description: Compliant C case: essential type bitfield destination.
********************************************************************************
*/

/* Compliant, and a permanent regression case.

   A bit-field's essential type is the type able to represent it (Appendix D.4), not
   the storage unit it was declared in. That was right on the *read* side and
   wrong on the *write* side: the destination reached the check as a
   QualType, which says uint32_t however few bits the field has, so an 8-bit value
   assigned to an 8-bit field looked like a widening assignment to 32 bits. R101
   reported it, and R098 missed the narrowing case in the same breath.

   Every assignment below writes a value whose essential width is exactly the width
   Appendix D.4 gives the destination field, so none of them changes width at all and
   the file must produce nothing. The companion non-compliant case is
   nc_ess_bitfield_destination.c, where the widths really do differ.

   The sibling nc_ess_bitfield_narrowing.c covers the same rules with the bit-field as
   the source. */

#include <stdint.h>

typedef struct
{
    uint32_t sdi     : 2;
    uint32_t label   : 8;
    uint32_t counter : 12;
    uint32_t rest    : 10;
} word_t;

static void compose(word_t* out, uint8_t small, uint16_t medium);
static void compose(word_t* out, uint8_t small, uint16_t medium)
{
    /* A 2-bit field is essentially uint8_t, and so is the masked uint8_t value: the
       widths match, so there is nothing to widen and nothing to narrow. */
    out->sdi = small & 0x3U;

    /* An 8-bit field is essentially uint8_t too, taking an 8-bit composite. */
    out->label = small & 0xFFU;

    /* A 12-bit field is essentially uint16_t, taking a uint16_t composite. */
    out->counter = medium & 0x0FFFU;

    /* A plain value rather than a composite, at the field's own essential width. */
    out->rest = medium & 0x03FFU;

    /* Field to field, both essentially uint8_t. */
    out->sdi = out->label & 0x3U;
}
