/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_void_pointer_allocator.c
* Description: Compliant case for MISRA C:2025 Rule 11.5 (R108).
********************************************************************************
*/

/* R108 (11.5) compliant: the pointer an allocator returns, turned into an object pointer
   IMMEDIATELY -- exception 2. The Standard guarantees what malloc, calloc,
   realloc and aligned_alloc return is aligned for any object, so the conversion loses
   nothing; MISRA's own compliant example is the implicit form, and the explicit one,
   the parenthesised one, an argument and a return are the same conversion.

   R150 (21.3) rides along on every call: that rule forbids the functions outright. */
#include <stdint.h>
#include <stdlib.h>

static void take(int32_t* block);
static void take(int32_t* block)
{
    free(block);                                    //@ R150
}

static int32_t* make(size_t count);
static int32_t* make(size_t count)
{
    int32_t* first  = malloc(count);                //@ R150
    int32_t* second = (int32_t*)calloc(count, 4U);  //@ R150
    int32_t* third  = (int32_t*)(malloc(count));    //@ R150

    first = realloc(first, count * 2U);             //@ R150
    take(malloc(count));                            //@ R150
    take(second);
    take(third);
    take(first);

    return malloc(count);                           //@ R150
}
