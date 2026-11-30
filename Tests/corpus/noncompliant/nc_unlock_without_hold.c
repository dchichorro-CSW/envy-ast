/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unlock_without_hold.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.17 (R190).
********************************************************************************
*/

/* R190 (22.17) — a mutex unlocked, or waited on, by a thread that does not hold it.

   The core reported is what a block settles on its own: a non-recursive mutex is held at
   most once, so once this block has unlocked it the thread holds it no longer, whoever
   took the lock — and a further unlock, or a wait naming it, is then a breach wherever
   that lock came from.

   A lock taken by a caller and released here proves nothing and is deliberately never
   reported; that is the undecidable half of the rule, and c_unlock_without_hold.c holds
   the shape. */

#include <stddef.h>
#include <threads.h>

static mtx_t s_lock;
static mtx_t s_other;
static cnd_t s_ready;

static void set_up(void);
static void set_up(void)
{
    (void)mtx_init(&s_lock, mtx_plain);
    (void)mtx_init(&s_other, mtx_plain);
    (void)cnd_init(&s_ready);
}

static void unlock_twice(void);
static void unlock_twice(void)
{
    (void)mtx_lock(&s_lock);
    (void)mtx_unlock(&s_lock);
    (void)mtx_unlock(&s_lock);              //@ R190
}

/* Each mutex is tracked on its own: releasing s_other says nothing about s_lock. */
static void unlock_the_wrong_one(void);
static void unlock_the_wrong_one(void)
{
    (void)mtx_lock(&s_lock);
    (void)mtx_lock(&s_other);
    (void)mtx_unlock(&s_other);
    (void)mtx_unlock(&s_lock);
    (void)mtx_unlock(&s_other);             //@ R190
}

/* A wait releases the mutex and reacquires it, which is only defined if the calling
   thread holds it on entry. */
static void wait_without_holding(void);
static void wait_without_holding(void)
{
    (void)mtx_lock(&s_lock);
    (void)mtx_unlock(&s_lock);
    (void)cnd_wait(&s_ready, &s_lock);      //@ R190
    (void)mtx_unlock(&s_lock);
}

static void timed_wait_without_holding(const struct timespec* deadline);
static void timed_wait_without_holding(const struct timespec* deadline)
{
    (void)mtx_lock(&s_lock);
    (void)mtx_unlock(&s_lock);
    (void)cnd_timedwait(&s_ready, &s_lock, deadline);   //@ R190
    (void)mtx_unlock(&s_lock);
}
