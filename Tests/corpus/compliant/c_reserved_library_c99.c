/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_reserved_library_c99.c
* Description: Compliant case for MISRA C:2025 Rule 5.10 (R072).
********************************************************************************
*/

/* R072 (5.10) compliant in C99: names the library gained in C11, and the names of the
   bounds-checking annex, which is no part of the library clause the rule lists. Both
   were reported until 2026-10-17, when the list became the clause's own, edition by
   edition -- in C99 'aligned_alloc' and 'quick_exit' are the program's to use. */
//@std c99
#include <stddef.h>
#include <stdint.h>

static void *aligned_alloc(size_t alignment, size_t size);
static void *aligned_alloc(size_t alignment, size_t size)
{
    (void)alignment;
    (void)size;

    return NULL;
}

static void quick_exit(int32_t status);
static void quick_exit(int32_t status)
{
    (void)status;
}

static int32_t memcpy_s(void);
static int32_t memcpy_s(void)
{
    quick_exit(0);

    return (aligned_alloc(4U, 8U) == NULL) ? 0 : 1;
}
