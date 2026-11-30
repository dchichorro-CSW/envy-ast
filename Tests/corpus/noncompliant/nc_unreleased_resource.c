/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_unreleased_resource.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.1 (R174).
********************************************************************************
*/

/* R174 (22.1) — a resource this function takes from the library and neither releases nor
   hands anywhere else.

   Whether a release happens depends on the path taken, and the resource can be released
   by a function this pass never sees — that is what makes the rule Undecidable. What one
   body settles is the case where it owns the resource outright and does nothing with it
   at all: every use of the variable provably neither releases it nor lets it out, and
   among them there is no release. Such a resource has leaked on every path.

   R150 (21.3) and R153 (21.6) ride along on every call — those rules forbid the
   allocation and input/output functions outright, and this rule is about them. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void a_stream_never_closed(void);
static void a_stream_never_closed(void)
{
    FILE* fp = fopen("data.txt", "r");      //@ R174 R153

    if (fp != NULL)
    {
        (void)fgetc(fp);                    //@ R153
    }
}

static void a_block_never_freed(void);
static void a_block_never_freed(void)
{
    char* buffer = malloc(32U);             //@ R174 R150

    if (buffer != NULL)
    {
        (void)memset(buffer, 0, 32U);
        buffer[0] = 'a';
    }
}

/* Two resources, one released and one not: only the one that leaks is reported. */
static void one_of_two_released(void);
static void one_of_two_released(void)
{
    FILE* kept = fopen("kept.txt", "r");    //@ R153
    FILE* lost = fopen("lost.txt", "r");    //@ R174 R153

    (void)fgetc(kept);                      //@ R153
    (void)fgetc(lost);                      //@ R153
    (void)fclose(kept);                     //@ R153
}
