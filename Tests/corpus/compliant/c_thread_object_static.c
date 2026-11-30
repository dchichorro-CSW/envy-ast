/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_thread_object_static.c
* Description: Compliant case for MISRA C:2025 Rule 22.13 (R186).
********************************************************************************
*/

/* R186 compliant: thread and synchronization objects with static storage duration,
   so they outlive every thread that might refer to them.

   A pointer to such an object is not the object, so a parameter or a local pointer
   is left alone — the rule is about where the object itself lives. */
#include "c_thread_object_static.h"

#include <stddef.h>
#include <threads.h>


static thrd_t g_handle;
static mtx_t  g_lock;
static cnd_t  g_ready;
static tss_t  g_key;

static void start(void);
static void start(void)
{
    (void)mtx_init(&g_lock, mtx_plain);
    (void)cnd_init(&g_ready);
    (void)tss_create(&g_key, NULL);
    (void)thrd_create(&g_handle, &worker, NULL);
}

/* A handle reached through a pointer: the object lives wherever its owner put it. */
static void lock_through(mtx_t *lock);
static void lock_through(mtx_t *lock)
{
    mtx_t *alias = lock;

    (void)mtx_lock(alias);
}
