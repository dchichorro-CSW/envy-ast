/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_init_override_chains.c
* Description: Non-compliant case for MISRA C:2025 Rule 9.4 (R092).
********************************************************************************
*/

/* R092 (9.4) non-compliant: an element given a value twice through CHAINED designators,
   which this rule did not follow at all until 2026-10-16 -- it gave up on the whole list
   at the first one. A structure copied whole and then partly re-initialised through a
   designator has a member given twice too. Each finding is at the value that was lost. */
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

static struct point  g_twice[2]   = { [ 0 ].x = 1, [ 0 ].x = 2 };        //@ R092
static struct record g_replaced   = { .s.x = 1, .s = { 3, 4 } };          //@ R092
static struct record g_member     = { .s.x = 1, .s.x = 2 };               //@ R092
static int32_t       g_cell[2][2] = { [ 0 ][ 1 ] = 1, [ 0 ][ 1 ] = 2 };   //@ R092

static int32_t copied(struct point whole);
static int32_t copied(struct point whole)
{
    struct record updated = { .s = whole, .s.y = 9 };                    //@ R092

    return updated.s.x + g_twice[0].x + g_replaced.w + g_member.w + g_cell[0][0];
}
