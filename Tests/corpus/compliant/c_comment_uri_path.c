/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_comment_uri_path.c
* Description: Compliant case for MISRA C:2025 Rule 3.1 (R059).
********************************************************************************
*/

/* R059 compliant: URIs whose path holds what would otherwise open a comment -- the
   doubled slash of an empty segment, which RFC 3986 allows, and a star after a slash.
   Rule 3.1's first exception permits a URI of the form {scheme}://{path} whole, and
   until 2026-10-16 only the slashes after the scheme were passed over: the review of
   the change found the path's doubled slash reported, here and -- once the rule read
   headers -- in c_comment_uri_path.h. A URI holds no white space, so the first one
   ends it. */
#include <stdint.h>
#include "c_comment_uri_path.h"

/* The specification: https://example.com/spec//v2/index.html */
/* A mirror with empty segments: ftp://mirror.example.org//pub//files/ */
// Every source the build reads: http://example.org/src/*.c

static int32_t uri_path(void);
static int32_t uri_path(void)
{
    return URI_ONE - 1;
}
