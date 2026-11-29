/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_init_compound_duplicate.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.4 (R092).
********************************************************************************
*/

/* R092 (9.4) non-compliant: a compound literal is an initializer, and a value it names
   twice is lost exactly as one in a declaration's list would be. Until 2026-10-16 the rule
   was asked of a declaration's initializer only, so none of these was reported. Each
   finding is at the value that does not survive. */
#include <stdint.h>

struct pair
{
    int32_t first;
    int32_t second;
};

struct outer
{
    struct pair in;
    int32_t     z;
};

static int32_t twice(void);
static int32_t twice(void)
{
    const struct pair  a = (struct pair){ .first = 1,  //@ R092
                                          .first = 2 };
    const int32_t*     b = (int32_t[3]){ [0] = 1,      //@ R092
                                         [0] = 2 };
    const struct pair  c = (struct pair){ .first = 1,  //@ R092
                                          2, .first = 3 };
    const struct outer d = (struct outer){ .in.second = 1, //@ R092
                                           .in.second = 2 };

    return a.first + b[0] + c.second + d.z;
}
