/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_first_clause_decl.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 (Rule 14.2) non-compliant: a first clause that is a declaration, of something other
   than the loop counter -- the bound, a scratch pointer, a flag -- or of the counter with
   no initializer, which defines it without giving it the value the loop starts from, in
   words of its own -- and whose reads in the
   second and third clauses are Rule 9.1's (R089). */
#include <stddef.h>
#include <stdint.h>

static uint32_t bounded(const uint32_t *a, uint32_t len, uint32_t from);
static uint32_t bounded(const uint32_t *a, uint32_t len, uint32_t from)
{
    uint32_t i     = from;
    uint32_t total = 0U;

    for (uint32_t limit = len; i < limit; i++)              //@ R028
    {
        total += a[ i ];
    }

    return total;
}

static uint32_t scratch(const uint32_t *a, uint32_t from);
static uint32_t scratch(const uint32_t *a, uint32_t from)
{
    uint32_t i     = from;
    uint32_t total = 0U;

    for (const uint32_t *p = a; i < 4U; i++)                //@ R028
    {
        total += p[ i ];
    }

    return total;
}

static uint32_t flagged(const uint32_t *a, uint32_t from);
static uint32_t flagged(const uint32_t *a, uint32_t from)
{
    uint32_t i     = from;
    uint32_t total = 0U;

    for (uint32_t seen = 0U, other = 1U; i < 4U; i++)       //@ R028
    {
        total += a[ i ] + seen + other;
    }

    return total;
}

static uint32_t uninitialised(const uint32_t *a);
static uint32_t uninitialised(const uint32_t *a)
{
    uint32_t total = 0U;

    for (uint32_t i; i < 4U; i++)                           //@ R028 R089 R089
    {
        total += a[ i ];
    }

    return total;
}
