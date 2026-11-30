/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_init_chained_braced.c
* Description: Compliant case for MISRA C:2025 Rule 9.6 (R094).
********************************************************************************
*/

/* R094 (9.6) compliant: chained designators beside sub-objects given by position IN
   BRACES -- the rule's exception, when the braced initializer holds no chained designator
   and no chain of the list reaches inside the sub-object it initialises. The examples of
   Rules 9.2 and 9.6 are of these shapes: a braced row beside a chain into another row, a
   chain ending a row with the next row in braces, and a braced element after a chained
   one. The first two were reported until 2026-10-16. */
#include <stdint.h>

struct pair
{
    int32_t x;
    int32_t y;
};

struct holder
{
    struct pair first;
    struct pair second;
};

static int16_t       g_rows[2][3] = { { 7, 8, 9 }, [ 1 ][ 0 ] = 1 };
static int16_t       g_ends[2][3] = { [ 0 ][ 2 ] = 3, { 4, 5, 6 } };
static struct pair   g_pairs[3]   = { [ 0 ].y = 4, [ 2 ] = { 5, 6 } };
static struct holder g_holder     = { .first.x = 1, .first.y = 2, { 3, 4 } };

static int32_t use(void);
static int32_t use(void)
{
    return ( int32_t ) g_rows[0][0] + ( int32_t ) g_ends[0][0] + g_pairs[2].x + g_holder.second.y;
}
