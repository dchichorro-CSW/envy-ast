/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_unreleased_resource.c
* Description: Compliant case for MISRA C:2025 Rule 22.1 (R174).
********************************************************************************
*/

/* R174 (22.1) compliant: every resource is released, or is handed somewhere that takes
   responsibility for it.

   The last four functions are what keeps the rule sound rather than merely quiet. A
   release on one path only leaves which path runs undecided, so nothing is claimed. A
   pointer given to a project function may well be released by it — a cleanup helper is the
   ordinary arrangement. A returned or stored resource belongs to whoever receives it. And
   an allocator this project wrote is not the library's.

   R150 (21.3) and R153 (21.6) ride along on every call — those rules forbid the
   allocation and input/output functions outright. */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE* s_kept;

static void release_the_stream(FILE* stream);
static void release_the_stream(FILE* stream)
{
    if (stream != NULL)
    {
        (void)fclose(stream);               //@ R153
    }
}

static void* project_alloc(size_t size);
static void* project_alloc(size_t size)
{
    static char s_pool[64];

    return (size <= sizeof(s_pool)) ? &s_pool[0] : NULL;
}

static void closed_before_returning(void);
static void closed_before_returning(void)
{
    FILE* fp = fopen("data.txt", "r");      //@ R153

    (void)fgetc(fp);                        //@ R153
    (void)fclose(fp);                       //@ R153
}

static void freed_before_returning(void);
static void freed_before_returning(void)
{
    char* buffer = malloc(32U);             //@ R150

    (void)memset(buffer, 0, 32U);
    free(buffer);                           //@ R150
}

/* Released on one path only: which path runs is the undecidable half. */
static void closed_on_one_path(int flag);   //@ R207
static void closed_on_one_path(int flag)    //@ R207
{
    FILE* fp = fopen("data.txt", "r");      //@ R153

    if (flag != 0)
    {
        (void)fclose(fp);                   //@ R153
    }
}

/* Handed to a helper, which is where the release lives. */
static void handed_to_a_helper(void);
static void handed_to_a_helper(void)
{
    FILE* fp = fopen("data.txt", "r");      //@ R153

    release_the_stream(fp);
}

/* Stored where it outlives the function; releasing it is no longer this function's job. */
static void stored_for_later(void);
static void stored_for_later(void)
{
    FILE* fp = fopen("data.txt", "r");      //@ R153

    s_kept = fp;
}

/* Not the library's allocator, so nothing here is a resource the rule speaks about. */
static void from_the_project_pool(void);
static void from_the_project_pool(void)
{
    char* buffer = project_alloc(16U);      //@ R108

    if (buffer != NULL)
    {
        buffer[0] = 'a';
    }
}

/* tmpfile opens a stream too, but Rule 22.1 is stated for malloc, calloc, realloc,
   aligned_alloc and fopen alone, so a temporary file left open is not this rule's finding.
   It was until 2026-10-16. */
static void a_temporary_never_closed(void);
static void a_temporary_never_closed(void)
{
    FILE* scratch = tmpfile();              //@ R153

    /* fputc declares an int parameter, so the character constant changes category on
       the way in -- MISRA's own Rule 21.13 example carries the cast for this reason. */
    (void)fputc((int)'x', scratch);         //@ R153
}
