/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: other.c
* Description: Source file of the whole-program case c_defining_name_other_kinds.
********************************************************************************
*/

/* Members, parameters, a function type's parameter, enumeration constants and labels
   that repeat each other freely: none of them has linkage, and none takes a name that
   defines something with linkage. One member is named like a function the program only
   declares, which defines nothing. The goto is Rule 15.1's (R002), there so that the
   label is used. */
#include <stdint.h>
#include "defs.h"

struct pair
{
    int32_t first;
    int32_t only_declared;
};

typedef int32_t (*step_t)(int32_t first);

enum { STAGE_ONE, STAGE_TWO };

static int32_t step(int32_t first);
static int32_t step(int32_t first)
{
    return first;
}

static int32_t pick(int32_t second);
static int32_t pick(int32_t second)
{
    return second;
}

int32_t other_total(void)
{
    const struct pair p      = { 1, 2 };
    const step_t      walker = &step;
    int32_t           first  = p.first + p.only_declared + pick(3) + walker(4);

    if (first > 0)
    {
        goto done;                            //@ R002
    }

    first = first + (int32_t)STAGE_TWO + (int32_t)STAGE_ONE;

done:
    return first + defs_total() + defs_local() + g_total;
}
