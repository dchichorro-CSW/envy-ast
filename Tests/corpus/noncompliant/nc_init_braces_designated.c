/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_init_braces_designated.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.2 (R090).
********************************************************************************
*/

/* R090 (9.2) non-compliant: a positional value that lands inside an aggregate sub-object
   with no braces of its own, where a designator moved the position into it or past
   it -- and a designator naming a whole sub-object given a scalar. Reading the target off
   the value's ordinal missed each of these. The grid is the shape of Rule 9.2's own
   non-compliant example: the values after `[ 1 ][ 0 ] = 4` initialise the rest of row 1
   positionally, without braces. */
#include <stdint.h>

struct point
{
    int32_t x;
    int32_t y;
};

struct before
{
    int32_t      c;
    struct point p;
    int32_t      d;
};

struct record
{
    int32_t      w;
    struct point s;
    int32_t      z;
};

struct trailing
{
    int32_t      a;
    int32_t      b;
    int32_t      c;
    struct point p;
};

static struct before g_after_scalar = { .c = 1, 2, 3 };                   //@ R090
static struct record g_after_chain  = { .s.x = 1, 2, 3 };                 //@ R090 R094
static int16_t       g_grid[2][3]   = { { 1, 2, 3 }, [ 1 ][ 0 ] = 4, 5, 6 }; //@ R090 R094
static struct record g_whole        = { .s = 5, 6 };                      //@ R090

/* Three shapes the ordinal reading answered wrongly before 2026-10-16: values after a
   designator running on into the last member, a designator giving a whole sub-object a
   scalar and nothing else, and a designator back to the first member with the values
   after it running into a sub-object -- that one was reported as a duplicate instead. */
static struct trailing g_into_last  = { .c = 1, 2, 3 };                   //@ R090
static struct record   g_whole_only = { .s = 5 };                         //@ R090
static struct record   g_back_again = { .z = 9, .w = 1, 2, 3 };           //@ R090

static int32_t use(void);
static int32_t use(void)
{
    return g_after_scalar.d + g_after_chain.z + g_grid[0][0] + g_whole.z + g_into_last.p.y +
           g_whole_only.z + g_back_again.z;
}
