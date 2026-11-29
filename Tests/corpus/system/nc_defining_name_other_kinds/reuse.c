/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: reuse.c
* Description: Source file of the whole-program case nc_defining_name_other_kinds.
********************************************************************************
*/

/* The reuses, in name spaces the rules name and which until 2026-10-17 the whole-program
   facts did not hold: a member, a parameter of a definition, an enumeration constant and
   a label. Each takes a name that defines an object with external linkage in defs.c. A
   parameter of a function type and one of a prototype are spelled the same way and are
   reported since 2026-10-18. And a tag beside a static object of its own unit reuses the
   static's name -- Rule 5.9 -- which until then passed as the static itself; Rule 5.7
   (R069) reports the tag as well, and Rule 8.3 (R083) no longer reads the tag and the
   object as two declarations of one object, which it did until the same day. The goto is
   Rule 15.1's (R002), there so that the label is used. */
#include <stdint.h>
#include "reuse.h"

struct holder
{
    int32_t g_alpha;                          //@ R070
};

typedef int32_t (*visit_t)(int32_t g_gamma);  //@ R070

enum { g_delta = 7 };                         //@ R070

static int32_t s_tally = 0;

struct s_tally                                //@ R071 R069
{
    int32_t value;
};

static int32_t visit(int32_t value);
static int32_t visit(int32_t value)
{
    return value;
}

static int32_t take(int32_t g_beta);          //@ R070
static int32_t take(int32_t g_beta)           //@ R070
{
    return g_beta;
}

int32_t reuse_total(void)
{
    const struct holder   h       = { 1 };
    const struct s_tally  t       = { 2 };
    const visit_t         visitor = &visit;
    int32_t               total   = h.g_alpha + t.value + take(3) + visitor(4) + s_tally;

    if (total > 0)
    {
        goto g_eps;                           //@ R002
    }

    total = total + (int32_t)g_delta;

g_eps:                                        //@ R070
    return total;
}

int32_t reuse_again(void)
{
    return s_tally;
}
