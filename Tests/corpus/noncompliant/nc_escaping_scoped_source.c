/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_escaping_scoped_source.c
* Description: Non-compliant case for MISRA C:2025 Rule 18.6 (R127).
********************************************************************************
*/

/* R127 (18.6) non-compliant: the address of an object of a NESTED block stored where it
   outlives the object -- through a pointer parameter into the caller's object, and into an
   object with static storage duration. Such an object ends with its block, before the
   function does, and the finding says so. An object of the function body's own block ends
   with the call, and is reported in those words. */
#include <stddef.h>
#include <stdint.h>

struct context
{
    int32_t* slot;
};

static int32_t* g_slot;

static void member_of_caller(struct context* c, int32_t key);
static void member_of_caller(struct context* c, int32_t key)
{
    if (key > 0)
    {
        int32_t nested = key;

        c->slot = &nested;                   //@ R127
        c->slot = NULL;
    }
}

static void pointee_of_caller(int32_t** out, int32_t count);
static void pointee_of_caller(int32_t** out, int32_t count)
{
    int32_t i = 0;

    for (i = 0; i < count; ++i)
    {
        int32_t step = i;

        *out = &step;                        //@ R127
    }
    *out = NULL;
}

static void into_static(int32_t key);
static void into_static(int32_t key)
{
    int32_t whole = key;

    g_slot = &whole;                         //@ R127
    {
        int32_t inner = key;

        g_slot = &inner;                     //@ R127
    }
    g_slot = NULL;
}

static void escaping_scoped_source(struct context* c, int32_t** out, int32_t key);
static void escaping_scoped_source(struct context* c, int32_t** out, int32_t key)
{
    member_of_caller(c, key);
    pointee_of_caller(out, key);
    into_static(key);
}
