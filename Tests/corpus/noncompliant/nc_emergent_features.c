/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_emergent_features.c
* Description: Non-compliant case for MISRA C:2025 Rule 1.4 (R049).
********************************************************************************
*/

/* R049 (1.4) — the bounds-checking interfaces of the Standard's optional annex.

   Two halves. The feature-test macro asks an implementation for them, and defining it to
   anything but zero is that request; the interfaces themselves are ordinary identifiers
   and are caught where they are used. Both are reported, because a project may reach the
   interfaces without the macro on an implementation that declares them anyway.

   Two other rules ride along on the definition and neither is a defect. R149 (20.15)
   forbids defining a reserved name, and the standard grants it *no* exception for this
   macro — so even the permitted 'define it to 0' form needs a deviation on 20.15. R055
   (2.5) is this toolchain: the UCRT headers never test the macro, so nothing expands it. */

#define __STDC_WANT_LIB_EXT1__ 1            //@ R049 R149 R055

#include <string.h>
#include <stdio.h>

static void copy_a_name(char* out, size_t size, const char* in);
static void copy_a_name(char* out, size_t size, const char* in)
{
    (void)strcpy_s(out, size, in);          //@ R049
}

static void copy_some_bytes(void* out, size_t size, const void* in, size_t count);
static void copy_some_bytes(void* out, size_t size, const void* in, size_t count)
{
    (void)memcpy_s(out, size, in, count);   //@ R049
}

static void open_a_file(FILE** stream, const char* name);
static void open_a_file(FILE** stream, const char* name)
{
    (void)fopen_s(stream, name, "r");       //@ R049
}
