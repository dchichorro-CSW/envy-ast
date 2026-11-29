/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stdlib_qsort.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.9 (R156).
********************************************************************************
*/

/* R156 non-compliant: uses the Standard Library search and sort functions, which
   Rule 21.9 forbids — both call back into user code the library cannot check. */
#include <stdlib.h>

static int compare_ints(const void* left, const void* right) //@ R207
{
    const int* a = (const int*)left;    //@ R108 R207
    const int* b = (const int*)right;   //@ R108 R207

    return *a - *b;
}

static void sort_values(int* data, size_t count); //@ R207
static void sort_values(int* data, size_t count) //@ R207
{
    qsort(data, count, sizeof(int), &compare_ints);   //@ R156
}

static void sort_twice(int* first, int* second, size_t count); //@ R207 R207
static void sort_twice(int* first, int* second, size_t count) //@ R207 R207
{
    qsort(first, count, sizeof(int), &compare_ints);    //@ R156
    qsort(second, count, sizeof(int), &compare_ints);   //@ R156
}

static const int* find_value(const int* key, const int* data, size_t count); //@ R207 R207 R207
static const int* find_value(const int* key, const int* data, size_t count) //@ R207 R207 R207
{
    return (const int*)bsearch(key, data, count, sizeof(int), &compare_ints);   //@ R156 R108
}
