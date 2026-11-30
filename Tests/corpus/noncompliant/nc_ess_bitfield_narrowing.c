/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_ess_bitfield_narrowing.c
* Description: Non-compliant case for MISRA C:2025 Rule 10.3 (R098).
********************************************************************************
*/

/* R098 non-compliant: a bit-field really is wider than what it is read into. Appendix
   D.4 makes a bit-field as wide as the lowest-rank type that can represent it, which is
   a genuine width -- so a field that needs more bits than the destination still narrows,
   and the rule must keep saying so. The companion compliant case is
   c_ess_bitfield_width.c, where the field fits. */

typedef unsigned char  uint8_t;   //@ R072
typedef unsigned short uint16_t;   //@ R072
typedef unsigned int   uint32_t;   //@ R072

typedef struct
{
    uint32_t counter : 12;
    uint32_t address : 20;
    uint32_t flags   : 9;
    uint32_t slot    : 4;
} status_register_t;

static void capture(const status_register_t* source, uint8_t* small, uint16_t* medium);
static void capture(const status_register_t* source, uint8_t* small, uint16_t* medium)
{
    /* 12 bits is essentially uint16_t; a uint8_t destination truncates it. */
    *small = source->counter;           //@ R098

    /* 20 bits is essentially uint32_t, wider than either destination. */
    *medium = source->address;          //@ R098

    *small = source->address;           //@ R098

    /* 9 bits is essentially uint16_t; uint16_t holds it, so this one is fine. */
    *medium = source->flags;

    /* The narrower essential type cuts the other way too: two 4-bit fields added
       together make a composite of essential type uint8_t, and assigning that to a
       wider object is Rule 10.6 -- the addition is performed at the narrower width,
       so any wrap has already happened by the time the value is widened. */
    *medium = source->slot + source->slot;          //@ R101

    /* Two 12-bit fields make a uint16_t composite, which a uint16_t destination holds
       at its own width -- no widening, so nothing to report. */
    *medium = source->counter + source->counter;
}
