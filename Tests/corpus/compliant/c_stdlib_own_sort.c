/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stdlib_own_sort.c
* Description: Compliant case for MISRA C:2025 Rule 21.9 (R156).
********************************************************************************
*/

/* R156 compliant: a sort written out in the project, with no call back into user
   code through a library function — what Rule 21.9 asks for in place of qsort. */
#include <stddef.h>

static void sort_values(int* data, size_t count); //@ R207
static void sort_values(int* data, size_t count) //@ R207
{
    size_t index = 0U;
    size_t scan  = 0U;
    size_t least = 0U;
    int    swap  = 0;                       //@ R207

    for (index = 0U; index < count; index = index + 1U)
    {
        least = index;

        for (scan = index + 1U; scan < count; scan = scan + 1U)
        {
            if (data[scan] < data[least])
            {
                least = scan;
            }
        }

        swap        = data[index];
        data[index] = data[least];
        data[least] = swap;
    }
}
