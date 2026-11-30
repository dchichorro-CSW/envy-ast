/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_first_clause_store.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 (Rule 14.2) non-compliant: a first clause whose call or store through a pointer
   cannot reach the loop counter -- a counter declared in its function whose address
   never leaves it, given no value by a store through a pointer or by a call that is
   handed nothing of it; and a counter of static storage given none by a store through a
   pointer of a type that cannot write it. */
#include <stdint.h>

static uint32_t measure(const uint32_t *a);
static uint32_t measure(const uint32_t *a)
{
    return a[ 0 ];
}

static uint32_t stored_elsewhere(const uint32_t *a, uint32_t len, uint32_t *count);
static uint32_t stored_elsewhere(const uint32_t *a, uint32_t len, uint32_t *count)
{
    uint32_t i     = 0U;
    uint32_t total = 0U;

    for (*count = 0U; i < len; i++)                                   //@ R028
    {
        total += a[ i ];
    }

    return total;
}

static uint32_t called_without_it(const uint32_t *a);
static uint32_t called_without_it(const uint32_t *a)
{
    uint32_t i     = 1U;
    uint32_t n     = 0U;
    uint32_t total = 0U;

    for (n = measure(a); i < n; i++)                                  //@ R028
    {
        total += a[ i ];
    }

    return total;
}

static uint32_t s_index = 0U;

static uint32_t other_type(const uint32_t *a, uint32_t len, uint16_t *mark);
static uint32_t other_type(const uint32_t *a, uint32_t len, uint16_t *mark)
{
    uint32_t total = 0U;

    for (*mark = 0U; s_index < len; s_index++)                        //@ R028
    {
        total += a[ s_index ];
    }

    return total;
}
