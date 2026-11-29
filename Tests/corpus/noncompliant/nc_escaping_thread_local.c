/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_escaping_thread_local.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) non-compliant: the address of a thread-local object stored in an object
   with static storage duration. The static object is still there when the thread ends,
   and from then on the address it holds is indeterminate -- whichever thread reads it,
   including one that never touched the thread-local object at all. A member of a static
   structure is the static structure's storage. */
#include <stdint.h>

struct registry
{
    int32_t* entry;
};

static _Thread_local int32_t t_status;
static int32_t*              g_shared;
static struct registry       g_registry;

static void publish(void);
static void publish(void)
{
    g_shared = &t_status;                    //@ R127
}

static void publish_local(void);
static void publish_local(void)
{
    static _Thread_local int32_t own = 0;
    static int32_t*              kept;

    kept = &own;                             //@ R127
    g_shared = kept;
}

static void publish_member(void);
static void publish_member(void)
{
    g_registry.entry = &t_status;            //@ R127
}
