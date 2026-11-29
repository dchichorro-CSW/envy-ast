/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_pointer_origin_redeclared.c
* Description: Compliant case for MISRA C:2025 Rules 18.3 and 18.2 (R124, R123).
********************************************************************************
*/

/* R124 and R123 (18.3, 18.2) compliant: two pointers into one array that is declared
   more than once. The header declares the pool and a constant pointer to its end; this
   file defines the pool, and a function redeclares a table at block scope. Each
   declaration is a separate node of the tree, but all of them declare one object, so a
   cursor into the defined array and the header's end pointer address the same array.
   Until 2026-10-16 the two declarations were compared as two objects, and every one of
   these was reported. */
#include <stddef.h>
#include <stdint.h>

#include "c_pointer_origin_redeclared.h"

uint8_t g_pool[64];

extern int32_t        g_table[8];        //@ R088
static int32_t* const g_table_first = &g_table[0];
int32_t               g_table[8];

static int32_t pool_owns_tail(void);
static int32_t pool_owns_tail(void)
{
    const uint8_t* cursor = &g_pool[60];

    return (cursor < g_pool_end) ? 1 : 0;
}

static ptrdiff_t pool_used(void);
static ptrdiff_t pool_used(void)
{
    return g_pool_end - g_pool;
}

static int32_t table_order(void);
static int32_t table_order(void)
{
    const int32_t* later = &g_table[4];

    return (g_table_first <= later) ? 1 : 0;
}

static int32_t block_redeclaration(void);
static int32_t block_redeclaration(void)
{
    const int32_t* first = &g_table[1];

    {
        extern int32_t g_table[8];           //@ R088
        const int32_t* second = &g_table[4];

        return (first < second) ? 1 : 0;
    }
}

static int32_t pointer_origin_redeclared(void);
static int32_t pointer_origin_redeclared(void)
{
    return pool_owns_tail() + (int32_t)pool_used() + table_order() + block_redeclaration();
}
