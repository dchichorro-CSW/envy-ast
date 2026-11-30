/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stream_handoff_in_loop.c
* Description: Compliant case for MISRA C:2025 Rule 22.4 (R177).
********************************************************************************
*/

/* R177 (22.4) compliant: the write is written before the call of the project that may
   reopen the stream, but a loop holds both, so on every pass but the first the call has
   already run when the write is made. The read-only claim ends at that call, and an order
   read off the page is not the order control takes: in the body of a for, of a while, and
   in the condition of a do-while. Until 2026-10-18 each of these was a finding of this
   Mandatory rule.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call. */

#include <stdint.h>
#include <stdio.h>

static void reopen_for_update(FILE* stream);
static void reopen_for_update(FILE* stream)
{
    (void)freopen("data.txt", "r+", stream);    //@ R153
}

static int32_t another_round(FILE* stream);
static int32_t another_round(FILE* stream)
{
    reopen_for_update(stream);

    return (feof(stream) == 0) ? 1 : 0;         //@ R153
}

static void reopened_later_in_a_for(void);
static void reopened_later_in_a_for(void)
{
    FILE*    in   = fopen("data.txt", "r");     //@ R153
    uint32_t pass = 0U;

    for (pass = 0U; pass < 2U; ++pass)
    {
        if (pass > 0U)
        {
            (void)fputs("x", in);               //@ R153
        }
        reopen_for_update(in);
    }

    (void)fclose(in);                           //@ R153
}

static void reopened_later_in_a_while(void);
static void reopened_later_in_a_while(void)
{
    FILE*    in    = fopen("data.txt", "rb");   //@ R153
    uint32_t count = 0U;

    while (count < 3U)
    {
        if (count != 0U)
        {
            (void)fputc((int32_t)'x', in);      //@ R153
        }
        reopen_for_update(in);
        count++;
    }

    (void)fclose(in);                           //@ R153
}

static void reopened_in_the_do_condition(void);
static void reopened_in_the_do_condition(void)
{
    FILE*    in    = fopen("data.txt", "r");    //@ R153
    uint32_t count = 0U;

    do
    {
        if (count != 0U)
        {
            (void)fputs("x", in);               //@ R153
        }
        count++;
    } while (another_round(in) != 0);

    (void)fclose(in);                           //@ R153
}
