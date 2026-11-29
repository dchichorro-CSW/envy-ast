/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_incomplete_implicit.c
* Description: Compliant case for MISRA C:2025 Rule 11.2 (R105).
********************************************************************************
*/

/* R105 (11.2) compliant: a pointer to an incomplete type kept as itself. The handle is
   passed, returned, compared and assigned as a pointer to the same incomplete type, given
   a null pointer constant (exception 1), and discarded with a cast to void (exception
   2) -- none of which converts it into another type. */
#include <stddef.h>

struct handle;

static struct handle* g_current = NULL;

static struct handle* pass_on(struct handle* h);
static struct handle* pass_on(struct handle* h)
{
    return h;
}

static int handles(struct handle* h);                      //@ R207
static int handles(struct handle* h)                       //@ R207
{
    struct handle* copy = pass_on(h);

    g_current = copy;
    (void)pass_on(copy);

    return (copy == NULL) ? 0 : 1;
}
