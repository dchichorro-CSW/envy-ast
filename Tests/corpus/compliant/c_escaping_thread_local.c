/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_escaping_thread_local.c
* Description: Compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) compliant: the address of a thread-local object, handed back to the caller
   or kept in another thread-local object. A thread-local object lives as long as its
   thread, which is longer than any call the thread makes, so returning its address --
   the way an errno location is written -- leaves nothing dangling, and a thread-local
   pointer to it ends with the same thread. Where a caller passed a pointer, whether the
   object it addresses outlives the thread is not visible, and nothing is claimed. Until
   2026-10-16 the first two were reported with a message saying the object died with the
   function. */
#include <stdint.h>

static _Thread_local int32_t  t_status;
static _Thread_local int32_t* t_current;

static int32_t* status_location(void);
static int32_t* status_location(void)
{
    return &t_status;
}

static int32_t* scratch_location(void);
static int32_t* scratch_location(void)
{
    static _Thread_local int32_t scratch = 0;

    return &scratch;
}

static void remember_status(void);
static void remember_status(void)
{
    t_current = &t_status;
}

static void hand_to_caller(int32_t** out);
static void hand_to_caller(int32_t** out)
{
    static _Thread_local int32_t own = 0;

    *out = &own;
}
