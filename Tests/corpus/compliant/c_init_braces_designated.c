/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_init_braces_designated.c
* Description: Compliant case for MISRA C:2025 Rule 9.2 (R090).
********************************************************************************
*/

/* R090 (9.2) compliant: every sub-object either braced, or reached by a designator that
   names a scalar inside it (exception 3). Which sub-object a positional value lands in is
   decided by the designators before it, and `{ .s = { 1, 2 }, 3 }` gives the 3 to the
   scalar AFTER s -- until 2026-10-16 it was matched to s by its ordinal and reported. An
   unnamed bit-field takes no initializer, and '{ 0 }' fills a union whose first member
   is a structure without further braces (the amplification). The two grids are the
   shapes exception 3 covers: a braced row beside a designator reaching into another row,
   and a designator ending one row followed by the next row in braces. */
#include <stdint.h>

struct point
{
    int32_t x;
    int32_t y;
};

struct record
{
    int32_t      w;
    struct point s;
    int32_t      z;
};

struct holder
{
    struct record inner;
    int32_t       tail;
};

struct padded
{
    uint32_t     : 4;
    struct point s;
    int32_t      z;
};

union shape                                         //@ R133
{
    struct point p;
    int32_t      n;
};

static struct record g_after     = { .s = { 1, 2 }, 3 };
static struct record g_paren     = { .s = { 1, 2 }, ( 3 ) };
static struct holder g_nested    = { .inner = { .s = { 1, 2 }, 3 }, 4 };
static struct record g_trailing  = { .s = { 1, 2 }, 3, };
static struct padded g_padded    = { { 1, 2 }, 3 };
static union shape   g_shapes[2] = { { 0 }, { 0 } };
static int16_t       g_grid_a[2][3] = { { 1, 2, 3 }, [ 1 ][ 2 ] = 4 };
static int16_t       g_grid_d[2][3] = { [ 0 ][ 2 ] = 4, { 5, 6, 7 } };

static int32_t use(void);
static int32_t use(void)
{
    return g_after.z + g_paren.z + g_nested.tail + g_trailing.z + g_padded.z + g_shapes[0].n +
           g_grid_a[0][0] + g_grid_d[0][0];
}
