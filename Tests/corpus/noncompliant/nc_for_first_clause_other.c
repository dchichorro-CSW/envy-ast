/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_for_first_clause_other.c
* Description: Non-compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 (Rule 14.2) non-compliant: a first clause that sets an object other than the loop
   counter. The counter is the object the update clause steps and the condition tests,
   and the first clause is where it starts: here it starts wherever the code before the
   loop left it, while the clause sets a pointer, an accumulator, or the start of the
   string being scanned. */
#include <stddef.h>
#include <stdint.h>

struct node
{
    struct node *next;
    uint32_t     value;
};

static uint32_t walk(const struct node *head, uint32_t n);
static uint32_t walk(const struct node *head, uint32_t n)
{
    const struct node *p;
    uint32_t           i     = 0U;
    uint32_t           total = 0U;

    for (p = head; i < n; i++)              //@ R028
    {
        if (p != NULL)
        {
            total += p->value;
            p = p->next;
        }
    }

    return total;
}

static uint32_t digits(const char *text);
static uint32_t digits(const char *text)
{
    const char *s = text;
    uint32_t    x;

    for (x = 0U; (*s >= '0') && (*s <= '9'); s++)   //@ R028
    {
        x += 1U;
    }

    return x;
}

static size_t span(const char *text);
static size_t span(const char *text)
{
    const char *s = text;
    const char *start;

    for (start = s; *s != '\0'; s++)        //@ R028
    {
    }

    return (size_t)(s - start);
}
