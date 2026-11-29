/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_thread_object_storage.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.13 (R186).
********************************************************************************
*/

/* R186 non-compliant: a thread or synchronization object with automatic or thread
   storage duration. Such an object has to outlive every thread that might use it,
   and one on the stack or in thread-local storage does not — the frame returns, or
   the thread ends, while another thread still holds a reference. */
#include "nc_thread_object_storage.h"

#include <stddef.h>
#include <threads.h>


static void spawn_local(void);
static void spawn_local(void)
{
    thrd_t handle;   //@ R186
    mtx_t  lock;   //@ R186

    (void)thrd_create(&handle, &worker, NULL);
    (void)mtx_init(&lock, mtx_plain);
}

static void wait_local(void);
static void wait_local(void)
{
    cnd_t ready;   //@ R186

    (void)cnd_init(&ready);
}

/* Thread storage duration is no better: the object dies with its own thread. */
static _Thread_local tss_t g_key;   //@ R186

static void register_key(void);
static void register_key(void)
{
    (void)tss_create(&g_key, NULL);
}
