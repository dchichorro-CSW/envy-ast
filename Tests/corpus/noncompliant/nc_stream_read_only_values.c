/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stream_read_only_values.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.4 (R177).
********************************************************************************
*/

/* R177 (22.4) non-compliant: a write to a stream variable every value of which, anywhere in
   its function, opens for reading only. The rule reads the variable's values in no order,
   so each of these is reported wherever the read-only open stands -- given by an
   assignment rather than the declaration, reopened with freopen to a mode that still only
   reads, or set to NULL once closed.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call too. */

#include <stdint.h>
#include <stdio.h>

static void opened_by_assignment(void);
static void opened_by_assignment(void)
{
    FILE* in;

    in = fopen("settings.txt", "r");        //@ R153

    (void)fputs("x", in);                   //@ R153 R177
    (void)fclose(in);                       //@ R153
}

static void reopened_still_reading(void);
static void reopened_still_reading(void)
{
    FILE* in = fopen("first.txt", "rb");    //@ R153

    in = freopen("second.txt", "r", in);    //@ R153

    (void)fputc((int32_t)'x', in);          //@ R153 R177
    (void)fclose(in);                       //@ R153
}

static void cleared_after_closing(void);
static void cleared_after_closing(void)
{
    FILE* in = fopen("log.txt", "r");       //@ R153

    (void)fwrite("abc", 1U, 3U, in);        //@ R153 R177
    (void)fclose(in);                       //@ R153
    in = NULL;
}

/* Both branches open for reading, so whichever ran, the stream reads only. */
static void read_only_in_either_branch(int32_t which);
static void read_only_in_either_branch(int32_t which)
{
    FILE* in;

    if (which != 0)
    {
        in = fopen("a.txt", "r");           //@ R153
    }
    else
    {
        in = fopen("b.txt", "rb");          //@ R153
    }

    (void)fprintf(in, "%d", which);         //@ R153 R177
    (void)fclose(in);                       //@ R153
}

/* Opened by an assignment on every pass of a loop, and after an early return. */
static void opened_by_assignment_in_a_loop(void);
static void opened_by_assignment_in_a_loop(void)
{
    FILE*    in   = NULL;
    uint32_t pass = 0U;

    for (pass = 0U; pass < 2U; ++pass)
    {
        in = fopen("settings.txt", "r");    //@ R153
        (void)fputs("x", in);               //@ R153 R177
        (void)fclose(in);                   //@ R153
    }
}

static void opened_by_assignment_then_checked(void);
static void opened_by_assignment_then_checked(void)
{
    FILE* in = NULL;

    in = fopen("settings.txt", "rb");       //@ R153
    if (in == NULL)
    {
        return;
    }

    (void)fputs("x", in);                   //@ R153 R177
    (void)fclose(in);                       //@ R153
}
