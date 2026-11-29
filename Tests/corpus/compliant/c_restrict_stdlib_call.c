/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_restrict_stdlib_call.c
* Description: Compliant case for MISRA C:2025 Rule 8.14 (R031).
********************************************************************************
*/

/* R031 compliant: calling a standard-library function whose parameters are
   restrict-qualified is fine. The guidelines do not govern the library, and the
   restrict lives in the system header, not in this file — so nothing is flagged. */
#include <string.h>

static void copy_block(char *dst, const char *src, unsigned n); //@ R207
static void copy_block(char *dst, const char *src, unsigned n) //@ R207
{
    (void)memcpy(dst, src, n);
}
