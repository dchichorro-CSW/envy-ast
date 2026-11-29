/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stdio_types_only.c
* Description: Compliant case for MISRA C:2025 Rule 21.6 (R153).
********************************************************************************
*/

/* R153 compliant: Rule 21.6 forbids the input/output *functions*, not the header,
   so including <stdio.h> for a type or a macro raises nothing on its own — unlike
   the header-based rules 21.4, 21.5, 21.10, 21.11 and 21.12, which forbid the
   include itself. */
#include <stdio.h>

typedef struct Sink
{
    FILE  *stream;
    size_t written;
    size_t limit;
} Sink;

static void configure(Sink *sink, size_t limit);
static void configure(Sink *sink, size_t limit)
{
    sink->stream  = NULL;
    sink->written = 0U;
    sink->limit   = limit;
}

size_t remaining(const Sink *sink);   //@ R088
size_t remaining(const Sink *sink)
{
    return sink->limit - sink->written;
}
