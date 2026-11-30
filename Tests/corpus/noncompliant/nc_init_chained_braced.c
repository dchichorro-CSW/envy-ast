/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_init_chained_braced.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.6 (R094).
********************************************************************************
*/

/* R094 (9.6) non-compliant: a braced sub-object given by position does NOT escape the rule
   when a chain of the same list reaches inside the sub-object it initialises, or when it
   holds a chained designator itself -- the exception is for neither. A plain value given
   by position beside a chain never escapes it. */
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

struct outer
{
    struct holder inner;
    int32_t       tail;
};

static int16_t       g_reached[2][2] = { { 1, 2 }, [ 0 ][ 1 ] = 3 };               //@ R094 R092 R091
static struct outer  g_nested        = { { .first.x = 1, .first.y = 2 }, .tail = 0, .inner.second.x = 5 }; //@ R094
static struct holder g_plain         = { .first.x = 1, 2, 3 };                    //@ R094 R090

static int32_t use(void);
static int32_t use(void)
{
    return g_reached[0][0] + g_nested.tail + g_plain.second.x;
}
