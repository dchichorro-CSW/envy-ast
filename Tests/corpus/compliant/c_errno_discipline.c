/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_errno_discipline.c
* Description: Compliant case for MISRA C:2025 Rules 22.8, 22.9 and 22.10 (R181, R182, R183).
********************************************************************************
*/

/* R181/R182/R183 compliant: the discipline the Standard's advice describes — clear
   errno, call the function, test errno — and errno tested only where such a call was
   made. A body that engages with errno at all raises nothing: which paths clear it and
   which test it is the undecidable half, deliberately passed over.

   Rule 21.10 bans <errno.h>, so R156 fires on the header's use here; this file is
   compliant with 22.8, 22.9 and 22.10, which is what it is here to show. */

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

static long parse_with_discipline(const char* text, int* failed); //@ R207 R207
static long parse_with_discipline(const char* text, int* failed) //@ R207 R207
{
    long value;                             //@ R207

    errno = 0;                        

    value = strtol(text, NULL, 10);

    if (errno != 0)                   
    {
        *failed = 1;
        value   = 0;
    }

    return value;
}

static double convert_with_discipline(const char* text, int* failed); //@ R207
static double convert_with_discipline(const char* text, int* failed) //@ R207
{
    double value;

    errno = 0;                        

    value = strtod(text, NULL);

    if (0 != errno)                   
    {
        *failed = 1;
        value   = 0.0;
    }

    return value;
}

static int no_errno_anywhere(int value);    //@ R207 R207
static int no_errno_anywhere(int value)     //@ R207 R207
{
    /* Neither calls an errno-setting function nor tests errno: nothing to say. */
    return value * 2;
}

static int32_t remove_by_name(const char* path);
static int32_t remove_by_name(const char* path)
{
    return (path == NULL) ? -1 : 0;
}

/* A permanent regression case, and the shape none of the bodies
   above reached: errno cleared, and never tested here.

   Rule 22.8 *requires* that clearing, and R183 used to report it as a test of errno —
   the two rules contradicting each other on one line. 18 of 23 R183 findings across the
   reference set were this. An assignment is a write; only the value's use is a test. */
static int32_t clear_without_testing(const char* path);
static int32_t clear_without_testing(const char* path)
{
    errno = 0;

    return remove_by_name(path);
}
