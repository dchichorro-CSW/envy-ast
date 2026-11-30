/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_pointer_origin_redeclared.c
* Description: Non-compliant case for MISRA C:2025 Rules 18.3 and 18.2 (R124, R123).
********************************************************************************
*/

/* R124 and R123 (18.3, 18.2) non-compliant: pointers into two different arrays, each
   declared more than once. Telling the declarations of one object apart from the
   objects themselves must not merge two arrays that merely share the way they are
   declared: an end pointer of one pool against a cursor into another, the difference
   between them, and a block-scope redeclaration of one table ordered against the
   other. */
#include <stddef.h>
#include <stdint.h>

extern uint8_t        g_front[32];       //@ R088
extern uint8_t        g_back[32];        //@ R088
static uint8_t* const g_front_end = &g_front[32];
static uint8_t* const g_back_end  = &g_back[32];
uint8_t               g_front[32];
uint8_t               g_back[32];

static int32_t wrong_pool(void);
static int32_t wrong_pool(void)
{
    const uint8_t* cursor = &g_back[4];

    return (cursor < g_front_end) ? 1 : 0;   //@ R124
}

static ptrdiff_t across_pools(void);
static ptrdiff_t across_pools(void)
{
    return g_back_end - g_front;             //@ R123
}

static int32_t block_redeclaration(void);
static int32_t block_redeclaration(void)
{
    const uint8_t* first = &g_front[1];

    {
        extern uint8_t g_back[32];           //@ R088
        const uint8_t* second = &g_back[4];

        return (first < second) ? 1 : 0;    //@ R124
    }
}

static int32_t pointer_origin_redeclared(void);
static int32_t pointer_origin_redeclared(void)
{
    return wrong_pool() + (int32_t)across_pools() + block_redeclaration();
}
