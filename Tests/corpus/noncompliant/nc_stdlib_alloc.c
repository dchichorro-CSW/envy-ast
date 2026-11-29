/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stdlib_alloc.c
* Description: Non-compliant case for MISRA C:2025 Rule 21.3 (R150).
********************************************************************************
*/

/* R150 non-compliant: uses the Standard Library's dynamic memory allocation and
   deallocation functions, which Rule 21.3 forbids. */
#include <stdlib.h>

static void allocate_and_release(void);
static void allocate_and_release(void)
{
    void* block  = malloc(64);           //@ R150
    void* zeroed = calloc(4, 16);        //@ R150
    void* grown  = realloc(block, 128);  //@ R150

    free(grown);                         //@ R150
    free(zeroed);                        //@ R150
}
