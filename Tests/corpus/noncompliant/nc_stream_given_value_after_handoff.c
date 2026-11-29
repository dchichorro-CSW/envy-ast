/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stream_given_value_after_handoff.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.4 (R177).
********************************************************************************
*/

/* R177 (22.4) non-compliant: the stream was handed to a function of the project, which
   ends the read-only claim at that call -- but the variable is given a read-only stream
   again on every way from the call to the write, so the write reaches a stream the call
   never saw. The value is given after the call in the same block, in a block that
   encloses the write, in a loop body ahead of the write with the call after it, and by
   the variable's own declaration in a loop body. Each write is to a stream opened for
   reading only. The batch's first cut of the claim lost every one of these; the binary
   before 2026-10-18 reported them all.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call too. */

#include <stdint.h>
#include <stdio.h>

static void reopen_for_append(FILE* stream);
static void reopen_for_append(FILE* stream)
{
    (void)freopen("data.txt", "a", stream);     //@ R153
}

static void reopened_after_the_call(void);
static void reopened_after_the_call(void)
{
    FILE* in = fopen("a.txt", "r");             //@ R153

    reopen_for_append(in);
    (void)fclose(in);                           //@ R153
    in = fopen("b.txt", "r");                   //@ R153
    (void)fputs("x", in);                       //@ R153 R177
    (void)fclose(in);                           //@ R153
}

static void reopened_in_the_enclosing_block(int32_t again);
static void reopened_in_the_enclosing_block(int32_t again)
{
    FILE* in = fopen("a.txt", "r");             //@ R153

    reopen_for_append(in);
    (void)fclose(in);                           //@ R153
    if (again != 0)
    {
        in = fopen("b.txt", "r");               //@ R153
        (void)fputs("x", in);                   //@ R153 R177
        (void)fclose(in);                       //@ R153
    }
}

static void reopened_each_pass(void);
static void reopened_each_pass(void)
{
    FILE*    in   = NULL;
    uint32_t pass = 0U;

    for (pass = 0U; pass < 2U; ++pass)
    {
        in = fopen("data.txt", "r");            //@ R153
        (void)fputs("x", in);                   //@ R153 R177
        reopen_for_append(in);
        (void)fclose(in);                       //@ R153
    }
}

static void declared_each_pass(void);
static void declared_each_pass(void)
{
    uint32_t pass = 0U;

    for (pass = 0U; pass < 2U; ++pass)
    {
        FILE* in = fopen("data.txt", "rb");     //@ R153

        (void)fputc((int32_t)'x', in);          //@ R153 R177
        reopen_for_append(in);
        (void)fclose(in);                       //@ R153
    }
}
