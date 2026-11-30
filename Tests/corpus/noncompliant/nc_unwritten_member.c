/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unwritten_member.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.1 (R089).
********************************************************************************
*/

/*
 * R089 - MISRA C:2025 Rule 9.1: a member read that nothing in the function ever
 * writes, beside members that are written. The amplification counts each member and
 * each element as an object of its own, so setting a different one answers for
 * nothing; until 2026-10-16 any write to the aggregate silenced every read of it.
 * The aggregate's address never leaves, so no other function can have set it.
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

typedef struct
{
    int32_t buffer[4];
    int32_t length;
} array_holder_t;

static int32_t other_member(void)
{
    pair_t held;

    held.first = 1;

    return held.second;                             //@ R089
}

static int32_t nested_member(void)
{
    box_t held;

    held.high.first = 1;
    held.count      = 2;

    return held.high.second;                        //@ R089
}

static int32_t member_beside_array(void)
{
    array_holder_t held;

    held.buffer[0] = 1;

    return held.length;                             //@ R089
}

static int32_t members(void);
static int32_t members(void)
{
    return other_member() + nested_member() + member_beside_array();
}
