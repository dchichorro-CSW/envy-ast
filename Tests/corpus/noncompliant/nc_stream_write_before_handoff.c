/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stream_write_before_handoff.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.4 (R177).
********************************************************************************
*/

/* R177 (22.4) non-compliant: the read-only claim ends at a call of the project the stream
   is handed to, and these writes come before any such call could run -- written ahead of
   it outside any loop, in a loop the call is not in, or in a function whose call hands on
   another stream altogether. Each is a write to a stream that is still read-only when it
   is made. The second write of the first function comes after the call, which may have
   reopened the stream, and is not reported; the binary before 2026-10-18 reported it.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call too. */

#include <stdint.h>
#include <stdio.h>

static void reopen_for_append(FILE* stream);
static void reopen_for_append(FILE* stream)
{
    (void)freopen("data.txt", "a", stream);     //@ R153
}

static void written_then_handed_on(void);
static void written_then_handed_on(void)
{
    FILE* in = fopen("data.txt", "r");          //@ R153

    (void)fputs("x", in);                       //@ R153 R177
    reopen_for_append(in);
    (void)fputs("y", in);                       //@ R153
    (void)fclose(in);                           //@ R153
}

static void written_in_a_loop_then_handed_on(void);
static void written_in_a_loop_then_handed_on(void)
{
    FILE*    in   = fopen("data.txt", "rb");    //@ R153
    uint32_t pass = 0U;

    for (pass = 0U; pass < 2U; ++pass)
    {
        (void)fputc((int32_t)'x', in);          //@ R153 R177
    }
    reopen_for_append(in);

    (void)fclose(in);                           //@ R153
}

static void another_stream_handed_on(FILE* out);
static void another_stream_handed_on(FILE* out)
{
    FILE* in = fopen("data.txt", "r");          //@ R153

    reopen_for_append(out);
    (void)fprintf(in, "%d", 1);                 //@ R153 R177
    (void)fclose(in);                           //@ R153
}
