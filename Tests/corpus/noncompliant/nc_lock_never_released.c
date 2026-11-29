/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_lock_never_released.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.16 (R189).
********************************************************************************
*/

/* R189 (22.16) — a mutex this unit locks and nothing in it ever unlocks.

   The rule asks for an unlock on every path out of the locked region, which needs flow
   analysis, and its own note concedes that pairing a lock with an unlock in the *same
   function* is good practice rather than an obligation — so "this body never unlocks it"
   proves nothing and is deliberately not a test.

   The core that does hold is the one 22.14 and 22.20 use, the case where the release is
   **absent altogether**, narrowed to the objects for which "this unit" and "the whole
   program" are the same thing. A mutex with internal linkage cannot be named anywhere
   else, so if this unit locks it and never unlocks it, no unlock exists in the program at
   all — whatever path control took, and whichever function did the locking. */

#include <stddef.h>
#include <threads.h>

static mtx_t s_never_released;
static mtx_t s_locked_elsewhere;
static mtx_t s_timed;

static void set_up(void);
static void set_up(void)
{
    (void)mtx_init(&s_never_released, mtx_plain);
    (void)mtx_init(&s_locked_elsewhere, mtx_plain);
    (void)mtx_init(&s_timed, mtx_timed);
}

static void take_and_keep(void);
static void take_and_keep(void)
{
    (void)mtx_lock(&s_never_released);       //@ R189
}

/* The lock and the would-be unlock need not be in one function — the rule is answered
   over the whole unit, and here no function unlocks it. */
static void take_it(void);
static void take_it(void)
{
    (void)mtx_lock(&s_locked_elsewhere);     //@ R189
}

static void use_it(void);
static void use_it(void)
{
    (void)mtx_trylock(&s_locked_elsewhere);
}

static void take_with_a_deadline(const struct timespec* deadline);
static void take_with_a_deadline(const struct timespec* deadline)
{
    (void)mtx_timedlock(&s_timed, deadline); //@ R189
}
