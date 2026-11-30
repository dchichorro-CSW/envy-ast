/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_use_after_destroy.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.15 (R188).
********************************************************************************
*/

/* R188 (22.15) — a synchronisation object or a thread-specific storage key reached after
   the same block destroyed it.

   Which threads are still running when a destruction happens is a whole-program question,
   which is what makes the rule Undecidable. The case reported here needs no other thread
   at all: the destroying thread reaches the object again itself, so it has plainly not
   terminated and the precondition the rule states is plainly not met. */

#include <stddef.h>
#include <threads.h>

static mtx_t s_lock;
static mtx_t s_spare;
static cnd_t s_ready;
static tss_t s_slot;

static void set_up(void);
static void set_up(void)
{
    (void)mtx_init(&s_lock, mtx_plain);
    (void)mtx_init(&s_spare, mtx_plain);
    (void)cnd_init(&s_ready);
    (void)tss_create(&s_slot, NULL);
}

static void lock_a_destroyed_mutex(void);
static void lock_a_destroyed_mutex(void)
{
    (void)mtx_destroy(&s_lock);
    (void)mtx_lock(&s_lock);                //@ R188
    (void)mtx_unlock(&s_lock);              //@ R188
}

static void signal_a_destroyed_condition(void);
static void signal_a_destroyed_condition(void)
{
    (void)cnd_destroy(&s_ready);
    (void)cnd_signal(&s_ready);             //@ R188
}

static void read_a_deleted_key(void);
static void read_a_deleted_key(void)
{
    (void)tss_delete(s_slot);
    (void)tss_get(s_slot);                  //@ R188
}

/* Destroying one twice is the same breach seen from the other side: the second call
   reaches an object whose storage has already gone back to the implementation. */
static void destroy_twice(void);
static void destroy_twice(void)
{
    (void)mtx_destroy(&s_spare);
    (void)mtx_destroy(&s_spare);            //@ R188
}
