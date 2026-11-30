/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_timed_mutex.c
* Description: Compliant case for MISRA C:2025 Rule 21.26 (R173).
********************************************************************************
*/

/* R173 compliant: every mutex the timed lock is applied to was created with the
   timed type, on its own or combined with the recursive one. A mutex this unit does
   not initialise says nothing either way, so nothing is claimed about it.

   R189 (22.16) rides along on each lock and is correct: this unit locks three mutexes of
   internal linkage and unlocks none of them, so no unlock exists in the program at all. */
#include <stdint.h>
#include <threads.h>

static mtx_t g_timed;
static mtx_t g_both;
static mtx_t g_plain;

static int guard(const struct timespec* deadline); //@ R207
static int guard(const struct timespec* deadline) //@ R207
{
    int taken = 0;                          //@ R207

    (void)mtx_init(&g_timed, mtx_timed);
    /* The C11 mutex flags are constants of an ANONYMOUS enumeration, so each is
       essentially signed (Appendix D.6.2.2) -- and Rule 10.1 gives a bitwise operator
       only essentially unsigned operands. Combining them is what the library asks for,
       so the operands are made unsigned for the combination and the result converted
       back to the type mtx_init declares. */
    (void)mtx_init(&g_both,
                   (int)((uint32_t)mtx_timed | (uint32_t)mtx_recursive));
    (void)mtx_init(&g_plain, mtx_plain);

    taken = mtx_timedlock(&g_timed, deadline);      //@ R189

    taken = taken + mtx_timedlock(&g_both, deadline);   //@ R189

    /* The plain mutex takes the plain lock, which is what it was created for. */
    taken = taken + mtx_lock(&g_plain);             //@ R189

    return taken;
}
