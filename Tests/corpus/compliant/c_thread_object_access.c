/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_thread_object_access.c
* Description: Compliant case for MISRA C:2025 Rule 22.12 (R185).
********************************************************************************
*/

/* R185 compliant: every threading object is reached only through the library functions
   the standard lists for its type. A mutex appears in the condition-variable waits too,
   because that is how a wait releases and reacquires it. */

#include <stddef.h>
#include <threads.h>

static mtx_t  s_lock;
static cnd_t  s_ready;
static thrd_t s_worker;
static tss_t  s_key;

static int run(void* arg);                  //@ R207
static int run(void* arg)                   //@ R207
{
    (void)arg;
    return 0;
}

static void set_up(void);
static void set_up(void)
{
    (void)mtx_init(&s_lock, mtx_plain);
    (void)cnd_init(&s_ready);
    (void)tss_create(&s_key, NULL);
    (void)thrd_create(&s_worker, &run, NULL);
}

static void wait_for_it(void);
static void wait_for_it(void)
{
    (void)mtx_lock(&s_lock);
    (void)cnd_wait(&s_ready, &s_lock);
    (void)mtx_unlock(&s_lock);
}

static void tear_down(void);
static void tear_down(void)
{
    (void)thrd_join(s_worker, NULL);
    (void)cnd_destroy(&s_ready);
    (void)mtx_destroy(&s_lock);
    (void)tss_delete(s_key);
}

/* sizeof does not evaluate its operand, so naming an object there accesses nothing of it.
   Reported until the review of 2026-10-16. */
static size_t size_of_a_mutex(void);
static size_t size_of_a_mutex(void)
{
    return sizeof(s_lock);
}

static size_t size_of_a_condition(void);
static size_t size_of_a_condition(void)
{
    const size_t size = sizeof(s_ready);

    return size;
}

static size_t size_of_a_thread_and_a_key(void);
static size_t size_of_a_thread_and_a_key(void)
{
    return sizeof(s_worker) + sizeof(s_key);
}
