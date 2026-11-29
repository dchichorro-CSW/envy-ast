/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stream_handed_to_project.c
* Description: Compliant case for MISRA C:2025 Rule 22.4 (R177).
********************************************************************************
*/

/* R177 (22.4) compliant: a stream opened for reading is handed to a function of the
   project before the write, and such a function may reopen it for writing -- the first
   one here does. Since 2026-10-18, the user's decision, the read-only claim ends at such
   a call: this Mandatory rule allows no deviation, so a write the call may run before is
   not reported. Until then each of these was a finding. The call comes first as a
   statement of its own, in the condition the write depends on, inside the write's own
   arguments, and after an open by assignment, to a function that reopens the stream only
   when asked to.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call; this
   file is compliant with 22.4, which is what it is here to show. */

#include <stdint.h>
#include <stdio.h>

static void reopen_for_append(FILE* stream);
static void reopen_for_append(FILE* stream)
{
    (void)freopen("data.txt", "a", stream);     //@ R153
}

static void maybe_reopen(FILE* stream, int32_t writable);
static void maybe_reopen(FILE* stream, int32_t writable)
{
    if (writable != 0)
    {
        (void)freopen("data.txt", "w", stream); //@ R153
    }
}

static int32_t stream_ready(FILE* stream);
static int32_t stream_ready(FILE* stream)
{
    return (ferror(stream) == 0) ? 1 : 0;       //@ R153
}

static void reopened_by_a_project_function(void);
static void reopened_by_a_project_function(void)
{
    FILE* in = fopen("data.txt", "r");          //@ R153

    reopen_for_append(in);

    (void)fputs("x", in);                       //@ R153
    (void)fclose(in);                           //@ R153
}

static void handed_on_in_the_condition(void);
static void handed_on_in_the_condition(void)
{
    FILE* in = fopen("data.txt", "rb");         //@ R153

    if (stream_ready(in) != 0)
    {
        (void)fputc((int32_t)'x', in);          //@ R153
    }

    (void)fclose(in);                           //@ R153
}

static void handed_on_in_the_arguments(void);
static void handed_on_in_the_arguments(void)
{
    FILE* in = fopen("data.txt", "r");          //@ R153

    (void)fprintf(in, "%d", stream_ready(in));  //@ R153
    (void)fclose(in);                           //@ R153
}

static void handed_on_after_an_assignment(int32_t writable);
static void handed_on_after_an_assignment(int32_t writable)
{
    FILE* in = NULL;

    in = fopen("data.txt", "r");                //@ R153
    maybe_reopen(in, writable);

    (void)fwrite("abc", 1U, 3U, in);            //@ R153
    (void)fclose(in);                           //@ R153
}
