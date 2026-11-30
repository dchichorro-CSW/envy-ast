/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_lock_never_released.c
* Description: Compliant case for MISRA C:2025 Rule 22.16 (R189).
********************************************************************************
*/

/* R189 (22.16) compliant: every mutex this unit locks is unlocked somewhere in it, or is
   one about which nothing can be claimed.

   The last two are what keeps the rule sound rather than merely quiet. A mutex **without
   internal linkage** may be unlocked by a unit this pass never sees, so it is left alone.
   And a mutex whose address leaves the threading API could be unlocked through whatever
   holds it — Rule 22.12 forbids that, but this rule does not lean on another being
   obeyed, so it stops claiming anything about such an object. */

#include <stddef.h>
#include <threads.h>

/* External linkage: another unit may hold the unlock. */
mtx_t        g_shared;                       //@ R042
static mtx_t s_paired;
static mtx_t s_released_elsewhere;
static mtx_t s_handed_out;

static void register_mutex(mtx_t* which);
static void register_mutex(mtx_t* which)   //@ R086
{
    (void)which;
}

static void set_up(void);
static void set_up(void)
{
    (void)mtx_init(&g_shared, mtx_plain);
    (void)mtx_init(&s_paired, mtx_plain);
    (void)mtx_init(&s_released_elsewhere, mtx_plain);
    (void)mtx_init(&s_handed_out, mtx_plain);
}

static void take_and_release(void);
static void take_and_release(void)
{
    (void)mtx_lock(&s_paired);
    (void)mtx_unlock(&s_paired);
}

/* The unlock is in a different function, which the rule expressly allows. */
static void take_it(void);
static void take_it(void)
{
    (void)mtx_lock(&s_released_elsewhere);
}

static void release_it(void);
static void release_it(void)
{
    (void)mtx_unlock(&s_released_elsewhere);
}

static void lock_a_shared_mutex(void);
static void lock_a_shared_mutex(void)
{
    (void)mtx_lock(&g_shared);
}

static void lock_after_handing_it_out(void);
static void lock_after_handing_it_out(void)
{
    register_mutex(&s_handed_out);           //@ R185
    (void)mtx_lock(&s_handed_out);
}
