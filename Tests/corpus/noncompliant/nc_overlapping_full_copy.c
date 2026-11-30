/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_overlapping_full_copy.c
* Description: Non-compliant case for MISRA C:2025 Rule 19.1 (R132).
********************************************************************************
*/

/* R132 (19.1) non-compliant: memcpy from a range onto that same range. Two equal ranges
   overlap completely, and memcpy is undefined whenever its ranges overlap at all; the
   exact-overlap exception belongs to an assignment of compatible types, and the one
   copying function the rule allows an overlap is memmove. Until 2026-10-16 an equal
   pair of ranges was passed over, citing the assignment's exception. A member reached
   through a pointer, or the object a pointer addresses, is the same object on both sides
   when it is spelled the same and nothing in it has an effect. */
#include <stdint.h>
#include <string.h>

struct frame
{
    uint8_t payload[8];
};

static void identical_ranges(uint8_t* raw, struct frame* fp, uint8_t** slot);
static void identical_ranges(uint8_t* raw, struct frame* fp, uint8_t** slot)
{
    uint8_t buffer[16] = { 0 };

    (void)memcpy(buffer, buffer, sizeof(buffer));        //@ R132
    (void)memcpy(&buffer[0], buffer, 4U);                //@ R132
    (void)memcpy(&buffer[3], &buffer[3], 4U);            //@ R132
    (void)memcpy(raw, raw, 8U);                          //@ R132
    (void)memcpy(fp->payload, fp->payload, 8U);          //@ R132
    (void)memcpy(*slot, *slot, 8U);                      //@ R132
}
