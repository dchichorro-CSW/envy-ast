/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_thread_reuse_relock.c
* Description: Compliant case for MISRA C:2025 Rules 22.11 and 22.18 (R184, R191).
********************************************************************************
*/

/* R184/R191 compliant: each thread is disposed of once, and a non-recursive mutex is
   unlocked before it is locked again. Unlocking clears the hold, so a lock-unlock-lock
   sequence is exactly what the rule asks for. */

#include <stddef.h>
#include <stdint.h>
#include <threads.h>

static thrd_t s_worker;
static mtx_t  s_lock;

static int run(void* ignore);               //@ R207
static int run(void* ignore)                //@ R207
{
    (void)ignore;
    return 0;
}

static void set_up(void);
static void set_up(void)
{
    (void)mtx_init(&s_lock, mtx_plain);
    (void)thrd_create(&s_worker, &run, NULL);
}

static void dispose_once(void);
static void dispose_once(void)
{
    (void)thrd_join(s_worker, NULL);
}

static void lock_and_release(void);
static void lock_and_release(void)
{
    (void)mtx_lock(&s_lock);
    (void)mtx_unlock(&s_lock);

    /* Locked again only after it was released. */
    (void)mtx_lock(&s_lock);
    (void)mtx_unlock(&s_lock);
}

/* What the scan holds is forgotten at a label, a case or a default and after a jump, so each
   of these disposes of the thread, or locks the mutex, once on every path. The review of
   2026-10-16 found the first two reported. */
static int32_t joined_on_two_paths(int32_t failed);
static int32_t joined_on_two_paths(int32_t failed)
{
    int32_t result = 0;

    if (failed != 0)
    {
        goto cleanup;                       //@ R002
    }

    (void)thrd_join(s_worker, NULL);
    return 0;

cleanup:
    result = 1;
    (void)thrd_join(s_worker, NULL);

    return result;
}

static int32_t disposed_in_one_case(int32_t which);
static int32_t disposed_in_one_case(int32_t which)
{
    int32_t result = 0;

    switch (which)
    {
    case 0:
        result = 1;
        (void)thrd_detach(s_worker);
        break;
    case 1:
        result = 2;
        (void)thrd_join(s_worker, NULL);
        break;
    default:
        result = 3;
        break;
    }

    return result;
}

static int32_t locked_once_on_either_path(int32_t fast);
static int32_t locked_once_on_either_path(int32_t fast)
{
    int32_t result = 0;

    if (fast != 0)
    {
        goto quick;                         //@ R002
    }

    (void)mtx_lock(&s_lock);
    result = 1;
    goto done;                              //@ R002

quick:
    result = 2;
    (void)mtx_lock(&s_lock);

done:
    (void)mtx_unlock(&s_lock);

    return result;
}
