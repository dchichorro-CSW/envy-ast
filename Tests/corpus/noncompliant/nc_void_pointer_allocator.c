/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_void_pointer_allocator.c
* Description: Non-compliant case for MISRA C:2025 Rule 11.5 (R108).
********************************************************************************
*/

/* R108 (11.5) non-compliant: a generic pointer becoming a pointer to an object where the
   allocator exception does not reach. The exception is for the result converted
   IMMEDIATELY: held in a void* first (MISRA's own non-compliant line), chosen by a ?:, or
   passed through a cast to void* on the way, it is a conversion of something else. And
   only the Standard Library's allocators are excepted -- the project's own is not
   guaranteed to align anything. */
#include <stdint.h>
#include <stdlib.h>

static void* project_alloc(size_t count);
static void* project_alloc(size_t count)
{
    return malloc(count);                           //@ R150
}

static void release(int32_t* block);
static void release(int32_t* block)
{
    free(block);                                    //@ R150
}

static void convert(size_t count);
static void convert(size_t count)
{
    void*    held   = malloc(count);                //@ R150
    int32_t* later  = held;                         //@ R108
    int32_t* chosen = (count > 1U) ? malloc(count) : malloc(1U); //@ R108 R150 R150
    int32_t* twice  = (int32_t*)(void*)malloc(count); //@ R108 R150
    int32_t* own    = project_alloc(count);         //@ R108

    release(later);
    release(chosen);
    release(twice);
    release(own);
}
