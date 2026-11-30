/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_comment_uri_edges.c
* Description: Non-compliant case for MISRA C:2025 Rule 3.1 (R059).
********************************************************************************
*/

/* R059 non-compliant: comment openers beside a URI rather than in it. The exception
   for {scheme}://{path} covers the URI and ends at the first white space, so what
   follows it is read as any comment text is (c_comment_uri_path.c holds the URIs
   themselves). Markers sit after a comment has closed. */
#include <stdint.h>

/* see http://example.org/a then // this */             //@ R059
// a URI http://example.org/x and then /* this          //@ R059
/* a URI ending a line: https://example.org/y
   // and an opener on the next */                      //@ R059

static int32_t uri_edges(void);
static int32_t uri_edges(void)
{
    return 0;
}
