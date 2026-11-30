/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stream_handoff_with_label.c
* Description: Compliant case for MISRA C:2025 Rule 22.4 (R177).
********************************************************************************
*/

/* R177 (22.4) compliant: the write is written before the call of the project that may
   reopen the stream, and a goto then jumps back over both, so the write can follow the
   call. The read-only claim ends at that call; a function holding a label is read as one
   in which any call may run before any write, since a jump can take control back to code
   written earlier. Until 2026-10-18 each of these was a finding of this Mandatory rule.

   The gotos break Rules 15.1 (R002) and 15.2 (R003), and Rule 21.6 bans the input/output
   functions (R153); this file is compliant with 22.4, which is what it is here to show. */

#include <stdint.h>
#include <stdio.h>

static int32_t reopen_to_write(FILE* stream);
static int32_t reopen_to_write(FILE* stream)
{
    return (freopen("data.txt", "w", stream) != NULL) ? 1 : 0;  //@ R153
}

static void retried_after_reopening(void);
static void retried_after_reopening(void)
{
    FILE*   in       = fopen("data.txt", "r");  //@ R153
    int32_t attempts = 0;

retry:
    if (attempts > 0)
    {
        (void)fputs("x", in);                   //@ R153
    }
    attempts++;
    if ((attempts < 2) && (reopen_to_write(in) != 0))
    {
        goto retry;                             //@ R002 R003
    }

    (void)fclose(in);                           //@ R153
}

static void written_again_after_reopening(int32_t count);
static void written_again_after_reopening(int32_t count)
{
    FILE*   in    = fopen("data.txt", "rb");    //@ R153
    int32_t round = 0;

again:
    if (round != 0)
    {
        (void)fwrite("abc", 1U, 3U, in);        //@ R153
    }
    round++;
    (void)reopen_to_write(in);
    if (round < count)
    {
        goto again;                             //@ R002 R003
    }

    (void)fclose(in);                           //@ R153
}

static void printed_after_reopening(void);
static void printed_after_reopening(void)
{
    FILE*   in   = fopen("data.txt", "r");      //@ R153
    int32_t done = 0;

top:
    if (done != 0)
    {
        (void)fprintf(in, "%d", done);          //@ R153
        (void)fclose(in);                       //@ R153
    }
    else
    {
        (void)reopen_to_write(in);
        done = 1;
        goto top;                               //@ R002 R003
    }
}
