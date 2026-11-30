/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_union_member_read.c
* Description: Compliant case for MISRA C:2025 Rule 19.3 (R134).
********************************************************************************
*/

/* R134 (19.3) compliant: every read is of the member that was last written.

   The last four functions are the shapes that must stay silent for the rule to be sound
   rather than merely quiet. Reading the character array is the guideline's own exemption —
   byte-wise access to the representation. Taking the object's address hands it to anything
   holding the pointer, so nothing can be claimed about it afterwards. A file-scope union
   can be written by any function in the program. And a read inside a branch is judged
   against what the block certainly wrote, so it is compliant on the same terms.

   R133 (19.2) rides along on each declaration; that rule disapproves of unions outright. */

#include <stdint.h>

union Value                                 //@ R133
{
    int32_t  as_signed;
    uint32_t as_unsigned;
    float    as_float;
    char     as_bytes[4];
};

/* The shape a hardware register takes in firmware, and the one the first cut of this
   rule reported on every line of. */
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

static union Value s_shared;                /* file scope: any function may write it */

static void store_a_value(union Value* target, int32_t value);
static void store_a_value(union Value* target, int32_t value)
{
    target->as_signed = value;
}

static int32_t read_what_was_written(void);
static int32_t read_what_was_written(void)
{
    union Value value;

    value.as_signed = 5;

    return value.as_signed;
}

static float rewritten_then_read(void);
static float rewritten_then_read(void)
{
    union Value value = { .as_signed = 1 };

    value.as_float = 4.5F;

    return value.as_float;
}

/* Byte-wise access to the representation is what the guideline exempts. */
static char first_byte_of_a_float(void);
static char first_byte_of_a_float(void)
{
    union Value value;

    value.as_float = 6.5F;

    return value.as_bytes[0];
}

/* The address escaped, so what the block last wrote proves nothing. */
static uint32_t read_after_the_address_escaped(void);
static uint32_t read_after_the_address_escaped(void)
{
    union Value value;

    value.as_float = 7.5F;
    store_a_value(&value, 3);

    return value.as_unsigned;
}

/* A file-scope union is outside the block's ownership entirely. */
static uint32_t read_a_shared_union(void);
static uint32_t read_a_shared_union(void)
{
    s_shared.as_float = 8.5F;

    return s_shared.as_unsigned;
}

/* Writing 'reg.bits.FIELD' writes *through* 'bits' and does not read it — which is what
   makes 'bits' the member holding a value, and what the first cut of this rule got wrong
   on every register-programming line of a firmware tree. Reading the member last written is
   then exactly what the rule asks for. */
static uint32_t programme_a_register(void);
static uint32_t programme_a_register(void)
{
    union Control reg;

    reg.value       = 0U;
    reg.bits.enable = 1U;
    reg.bits.mode   = 2U;

    return reg.bits.mode;
}

/* A read inside a branch is judged against what the block certainly wrote, so reading the
   written member there is compliant just as it is at the top level. */
static float read_the_written_member_under_a_condition(int32_t flag);
static float read_the_written_member_under_a_condition(int32_t flag)
{
    union Value value;
    float       result = 0.0F;

    value.as_float = 9.5F;

    if (flag != 0)
    {
        result = value.as_float;
    }

    return result;
}
