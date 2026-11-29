/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_init_override_shapes.c
* Description: Compliant case for MISRA C:2025 Rule 9.4 (R092).
********************************************************************************
*/

/* R092 (9.4) compliant: every element given one value, whatever the designators and left-out
   braces do to the position. `{ 0, 1, 2, .z = 3 }` fills w, s.x, s.y and then z, and
   `{ 1, 2, [ 1 ] = { 3, 4 } }` fills the first row and then the second -- both were
   reported as duplicates until 2026-10-16, by a position count that knew nothing of
   brace elision. A braced sub-object that leaves a member for a later designator gives
   that member one value too. */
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

static struct record g_elided   = { 0, 1, 2, .z = 3 };                    //@ R090
static int32_t       g_rows[2][2] = { 1, 2, [ 1 ] = { 3, 4 } };           //@ R090
static struct record g_completed = { .s = { 1 }, .s.y = 2 };
static struct point  g_table[2]  = { [ 0 ].x = 1, [ 1 ].x = 2 };

static int32_t use(void);
static int32_t use(void)
{
    return g_elided.z + g_rows[1][0] + g_completed.s.y + g_table[1].x;
}
