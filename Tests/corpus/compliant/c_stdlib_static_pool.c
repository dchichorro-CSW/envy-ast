/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stdlib_static_pool.c
* Description: Compliant case for MISRA C:2025 Rule 21.3 (R150).
********************************************************************************
*/

/* R150 compliant: storage carved out of a statically sized pool, which is what
   Rule 21.3 leaves in place of the library's allocator. */
#include <stddef.h>

static unsigned char g_pool[256];           //@ R207
static size_t        g_used = 0U;

static void* reserve(size_t bytes);
static void* reserve(size_t bytes)
{
    void* block = NULL;

    if ((g_used + bytes) <= sizeof(g_pool))
    {
        block  = &g_pool[g_used];
        g_used = g_used + bytes;
    }

    return block;
}
