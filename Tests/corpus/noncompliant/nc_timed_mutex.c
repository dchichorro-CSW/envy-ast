/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_timed_mutex.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.26 (R173).
********************************************************************************
*/

/* R173 non-compliant: the timed lock applied to a mutex that was not created able to
   time out. A plain mutex has no notion of a deadline, and what an implementation
   does with one is undefined.

   R189 (22.16) rides along on both locks and is correct: neither mutex is ever unlocked,
   and both have internal linkage, so no unlock exists in the program at all. */
#include <threads.h>

static mtx_t g_plain;
static mtx_t g_recursive;

static int guard(const struct timespec* deadline); //@ R207
static int guard(const struct timespec* deadline) //@ R207
{
    int taken = 0;                          //@ R207

    (void)mtx_init(&g_plain, mtx_plain);
    (void)mtx_init(&g_recursive, mtx_recursive);

    taken = mtx_timedlock(&g_plain, deadline); //@ R173 R189

    taken = taken + mtx_timedlock(&g_recursive, deadline); //@ R173 R189

    return taken;
}
