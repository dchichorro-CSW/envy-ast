/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_thread_lifecycle.c
* Description: Compliant case for MISRA C:2025 Rules 22.14, 22.19 and 22.20 (R187, R192, R193).
********************************************************************************
*/

/* R187/R192/R193 compliant: every synchronisation object this unit uses is initialised
   by its own library function, the storage key is created by tss_create, and each
   condition variable is waited on with one mutex only.

   The initialisation is in a different function from the use, which is the ordinary
   arrangement and the reason these rules are answered over the whole unit. */

#include <stddef.h>
#include <threads.h>

static mtx_t s_lock;
static cnd_t s_ready;
static tss_t s_slot;

static void set_up(void);
static void set_up(void)
{
    (void)mtx_init(&s_lock, mtx_plain);
    (void)cnd_init(&s_ready);
    (void)tss_create(&s_slot, NULL);
}

static void wait_for_it(void);
static void wait_for_it(void)
{
    (void)mtx_lock(&s_lock);
    (void)cnd_wait(&s_ready, &s_lock);
    (void)mtx_unlock(&s_lock);
}

static void signal_it(void);
static void signal_it(void)
{
    (void)mtx_lock(&s_lock);
    (void)cnd_signal(&s_ready);
    (void)mtx_unlock(&s_lock);
}

static void use_the_key(void* value);
static void use_the_key(void* value)
{
    (void)tss_set(s_slot, value);
    (void)tss_get(s_slot);
}

static void tear_down(void);
static void tear_down(void)
{
    (void)cnd_destroy(&s_ready);
    (void)mtx_destroy(&s_lock);
    (void)tss_delete(s_slot);
}
