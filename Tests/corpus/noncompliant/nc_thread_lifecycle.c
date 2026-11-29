/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_thread_lifecycle.c
* Description: Non-compliant case for R187, R192 and R193.
********************************************************************************
*/

/* R187 (22.14), R192 (22.19) and R193 (22.20).

   R187: a mutex or condition variable this unit uses and never initialises. Such an
   object has to be created explicitly before anything touches it.
   R193: the same for a thread-specific storage key, which tss_create must make.
   R192: one condition variable waited on with two different mutexes — the standard's
   own example, which spreads the two waits across two thread functions.

   R187 and R193 are reported at the object's *first use*, not at its declaration: the
   access is what the rule prohibits, and it is the line that has to change. */

#include <stddef.h>
#include <threads.h>

static mtx_t s_never_initialised;
static tss_t s_never_created;

static mtx_t s_first;
static mtx_t s_second;
static cnd_t s_shared;

static void lock_an_uninitialised_mutex(void);
static void lock_an_uninitialised_mutex(void)
{
    (void)mtx_lock(&s_never_initialised);   //@ R187
    (void)mtx_unlock(&s_never_initialised);
}

static void read_an_uncreated_key(void);
static void read_an_uncreated_key(void)
{
    (void)tss_get(s_never_created);         //@ R193
}

static void set_up(void);
static void set_up(void)
{
    (void)mtx_init(&s_first, mtx_plain);
    (void)mtx_init(&s_second, mtx_plain);
    (void)cnd_init(&s_shared);
}

static int wait_on_the_first(const void* ignore); //@ R207
static int wait_on_the_first(const void* ignore) //@ R207
{
    (void)ignore;
    (void)mtx_lock(&s_first);
    (void)cnd_wait(&s_shared, &s_first);
    (void)mtx_unlock(&s_first);
    return 0;
}

static int wait_on_the_second(const void* ignore); //@ R207
static int wait_on_the_second(const void* ignore) //@ R207
{
    (void)ignore;
    (void)mtx_lock(&s_second);
    (void)cnd_wait(&s_shared, &s_second);   //@ R192
    (void)mtx_unlock(&s_second);
    return 0;
}
