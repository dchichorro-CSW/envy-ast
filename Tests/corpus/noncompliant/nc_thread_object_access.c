/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_thread_object_access.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.12 (R185).
********************************************************************************
*/

/* R185 non-compliant: a threading object reached other than through the library
   functions that own it. What such an object *is* belongs to the implementation, so
   copying one, comparing two, or handing one to anything else treats a handle as data,
   and the Standard does not say what that means.

   The objects are at file scope because Rule 22.13 requires it; this file is about how
   they are accessed, not where they live. */

#include <threads.h>

static mtx_t  s_lock;
static mtx_t  s_spare;
static thrd_t s_worker;
static thrd_t s_other;
static cnd_t  s_ready;

static void copy_a_mutex(void);
static void copy_a_mutex(void)
{
    /* Copying the object rather than using it through the library. */
    s_spare = s_lock;                   //@ R185 R185
}

static int compare_threads(void);           //@ R207
static int compare_threads(void)            //@ R207
{
    /* thrd_equal exists for exactly this; the operator is not it. */
    return (s_worker == s_other) ? 1 : 0;   //@ R185 R185
}

static void hand_a_condition_elsewhere(void* sink);
static void hand_a_condition_elsewhere(void* sink)
{
    void** slot = (void**)sink;         //@ R108

    *slot = &s_ready;                   //@ R185
}
