/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_union_member_read.c
* Description: Non-compliant case for MISRA C:2025 Rule 19.3 (R134).
********************************************************************************
*/

/* R134 (19.3) — a union member read that is not the member last written.

   Which member last held a value depends on the path control took and on every function
   that can reach the object, which is what makes the rule Undecidable. What one block
   settles is the case where it owns the object outright: a union with automatic storage
   duration, written through one member by a statement of this block and then read through
   another.

   R133 (19.2) rides along on the declaration — that rule disapproves of unions at all, so
   any fixture for 19.3 has to declare one. */

#include <stdint.h>

union Value                                 //@ R133
{
    int32_t  as_signed;
    uint32_t as_unsigned;
    float    as_float;
    char     as_bytes[4];
};

static uint32_t punned_through_a_float(void);
static uint32_t punned_through_a_float(void)
{
    union Value value;

    value.as_float = 1.0F;

    return value.as_unsigned;               //@ R134
}

/* The member the initialiser names is the one that holds a value. */
static int32_t punned_from_an_initialiser(void);
static int32_t punned_from_an_initialiser(void)
{
    union Value value = { .as_float = 2.5F };

    return value.as_signed;                 //@ R134
}

/* Rewriting through a second member moves the answer, so only the last one is legitimate
   and the earlier member has stopped holding anything. */
static float rewritten_between_reads(void);
static float rewritten_between_reads(void)
{
    union Value value;
    float       first = 0.0F;

    value.as_float = 3.5F;
    first          = value.as_float;

    value.as_signed = 7;

    return first + value.as_float;          //@ R134
}

/* The register-programming idiom, which is where this rule earns its findings on real
   bare-metal code: the whole word is cleared, fields are written through the bitfield
   member, and then the whole word is read back to be stored. That last read is of a
   member the block did not write. */
union Control                               //@ R133
{
    uint32_t value;
    struct
    {
        uint32_t enable : 1;
        uint32_t mode   : 3;
        uint32_t rest   : 28;
    } bits;
};

static uint32_t assembled_through_bitfields(void);
static uint32_t assembled_through_bitfields(void)
{
    union Control reg;

    reg.value       = 0U;
    reg.bits.enable = 1U;
    reg.bits.mode   = 2U;

    return reg.value;                       //@ R134
}

/* A read inside a branch is still a read of what the block certainly wrote. */
static uint32_t read_under_a_condition(int32_t flag);
static uint32_t read_under_a_condition(int32_t flag)
{
    union Value value;
    uint32_t    result = 0U;

    value.as_signed = 9;

    if (flag != 0)
    {
        result = value.as_unsigned;         //@ R134
    }

    return result;
}
