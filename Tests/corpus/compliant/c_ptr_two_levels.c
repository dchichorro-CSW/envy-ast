/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ptr_two_levels.c
* Description: Compliant case for MISRA C:2025 Rule 18.5 (R126).
********************************************************************************
*/

/* R126 compliant: two pointer declarators applied consecutively is the limit Rule
   18.5 sets, and it is not exceeded. A pointer applied to a function's return type
   is not consecutive with the one that makes it a function pointer, so the common
   callback shapes stay clean. */
#include <stddef.h>

typedef int* IntPointer;

static char** g_arguments;

static int* (*g_factory)(void);

static IntPointer* g_slot;

static int** g_table[4];                    //@ R207

static int count_arguments(char* const* arguments, int limit); //@ R207 R207
static int count_arguments(char* const* arguments, int limit) //@ R207 R207
{
    int index = 0;                          //@ R207

    while ((index < limit) && (arguments[index] != NULL))
    {
        index = index + 1;
    }

    return index;
}
