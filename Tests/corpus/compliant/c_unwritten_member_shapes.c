/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_unwritten_member_shapes.c
* Description: Compliant case for MISRA C:2025 Rule 9.1 (R089).
********************************************************************************
*/

/*
 * R089 - MISRA C:2025 Rule 9.1: the member-level reads that must stay silent.
 *
 * A write counts only as what it sets, and three shapes are why it is not finer than
 * that. An element step ends the path -- which element `a[ i ]` set is a value question
 * -- so a written array answers for every element of it. The members of a union are one
 * object, so writing one and reading another is Rule 19.3's business, not this rule's:
 * the naive member-by-member reading put twenty-six false Mandatory findings on union
 * punning in the reference builds. And an _Atomic member is outside this rule entirely,
 * its amplification sending it to Rule 9.7. A member assigned as a whole sets every
 * member inside it.
 */
#include <stdint.h>

typedef struct
{
    int32_t first;
    int32_t second;
} pair_t;

typedef struct
{
    pair_t  high;
    int32_t count;
} box_t;

typedef union                                       //@ R133
{
    float    real;
    uint32_t bits;
    uint8_t  bytes[4];
} pun_t;

typedef struct
{
    union                                           //@ R133
    {
        int32_t as_int;
        int32_t as_flags;
    };
    int32_t tail;
} anonymous_t;

typedef struct
{
    int32_t buffer[4];
    int32_t length;
} array_holder_t;

typedef struct
{
    _Atomic int32_t guarded;
    int32_t         plain;
} atomic_holder_t;

static uint32_t union_member(void)
{
    pun_t value;

    value.real = 1.0F;

    return value.bits;                              //@ R134
}

static int32_t anonymous_union_member(void)
{
    anonymous_t value;

    value.as_int = 1;
    value.tail   = 2;

    return value.as_flags + value.tail;
}

static int32_t whole_member(void)
{
    box_t        held;
    const pair_t source = { 1, 2 };

    held.high  = source;
    held.count = 3;

    return held.high.second + held.count;
}

static int32_t element_written(void)
{
    array_holder_t held;

    held.buffer[0] = 1;
    held.length    = 1;

    return held.buffer[1] + held.length;
}

static int32_t atomic_member(void)
{
    atomic_holder_t held;

    held.plain = 1;

    return held.guarded + held.plain;
}

// Nothing in the function writes the aggregate at all, and the _Atomic member is still not
// this rule's to report. The core before 2026-10-16 reported exactly this read -- a false
// Mandatory finding on a guideline whose amplification hands the case to Rule 9.7.
static int32_t atomic_only(void)
{
    atomic_holder_t held;

    return held.guarded;
}

static int32_t shapes(void);
static int32_t shapes(void)
{
    return ( int32_t ) union_member() + anonymous_union_member() + whole_member() +
           element_written() + atomic_member() + atomic_only();
}
