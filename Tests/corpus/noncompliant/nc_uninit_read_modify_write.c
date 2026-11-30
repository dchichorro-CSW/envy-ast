/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_uninit_read_modify_write.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.1 (R089).
********************************************************************************
*/

/*
 * R089 - MISRA C:2025 Rule 9.1: a read-modify-write of an object nothing set reads it
 * before it has been set -- and is reported ONCE. The operation also sets the object, so
 * a later read is of an object that has been set, with a value made from the
 * indeterminate one: a consequence of the first breach, not a second. Clang's analysis
 * does not count a compound assignment or an increment as setting anything, and every
 * later read was reported as well until 2026-10-16.
 */
#include <stdint.h>

static int32_t compound(void)
{
    int32_t sum;

    sum += 1;                                       //@ R089

    return sum;
}

static int32_t increment(void)
{
    int32_t count;

    count++;                                        //@ R089

    return count + 1;
}

static int32_t decrement(void)
{
    int32_t level;

    --level;                                        //@ R089

    return level * 2;
}

static int32_t cascades(void);
static int32_t cascades(void)
{
    return compound() + increment() + decrement();
}
