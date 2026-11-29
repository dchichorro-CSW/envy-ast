/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stream_reopened_writable.c
* Description: Compliant case for MISRA C:2025 Rule 22.4 (R177).
********************************************************************************
*/

/* R177 (22.4) compliant: the variable once held a stream opened for reading, but somewhere
   in its function it is given one that writes -- reopened with fopen, freopen'd to a writing
   mode with or without keeping the result, or handed out by address -- so the write cannot
   be shown to reach a read-only stream. Until 2026-10-16 only the declaration's initialiser
   was read, and every one of these was a finding of this Mandatory rule.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call; this file
   is compliant with 22.4, which is what it is here to show. */

#include <stdint.h>
#include <stdio.h>

static void reopen_for_writing(FILE** stream);

static void closed_and_reopened(void);
static void closed_and_reopened(void)
{
    FILE* fp = fopen("data.txt", "r");      //@ R153

    (void)fclose(fp);                       //@ R153
    fp = fopen("data.txt", "w");            //@ R153

    (void)fputs("x", fp);                   //@ R153
    (void)fclose(fp);                       //@ R153
}

static void freopened_to_write(void);
static void freopened_to_write(void)
{
    FILE* fp = fopen("data.txt", "r");      //@ R153

    fp = freopen("data.txt", "w", fp);      //@ R153

    (void)fputs("x", fp);                   //@ R153
    (void)fclose(fp);                       //@ R153
}

static void freopened_in_a_branch(int32_t append);
static void freopened_in_a_branch(int32_t append)
{
    FILE* fp = fopen("data.txt", "r");      //@ R153

    if (append != 0)
    {
        (void)freopen("data.txt", "a", fp); //@ R153
    }

    (void)fputs("x", fp);                   //@ R153
    (void)fclose(fp);                       //@ R153
}

/* The reopen is written after the write, and runs before it on every pass but the first:
   an order read off the page is not the order control takes. */
static void reopened_later_in_a_loop(void);
static void reopened_later_in_a_loop(void)
{
    FILE*   fp    = fopen("data.txt", "r"); //@ R153
    int32_t round = 0;

    for (round = 0; round < 2; round++)
    {
        if (round > 0)
        {
            (void)fputs("x", fp);           //@ R153
        }
        fp = freopen("data.txt", "w", fp);  //@ R153
    }

    (void)fclose(fp);                       //@ R153
}

static void handed_out_by_address(void);
static void handed_out_by_address(void)
{
    FILE* fp = fopen("data.txt", "r");      //@ R153

    reopen_for_writing(&fp);

    (void)fputs("x", fp);                   //@ R153
    (void)fclose(fp);                       //@ R153
}

static void given_another_stream(FILE* out);
static void given_another_stream(FILE* out)
{
    FILE* fp = fopen("data.txt", "r");      //@ R153

    (void)fclose(fp);                       //@ R153
    fp = out;

    (void)fputs("x", fp);                   //@ R153
}

/* A copy of the pointer designates the same stream, so an freopen through the copy changes
   the stream this variable designates: the review of 2026-10-16 found the first of these
   reported, before and after the batch. */
struct stream_holder
{
    FILE* stream;
};

static void freopened_through_a_copy(void);
static void freopened_through_a_copy(void)
{
    FILE* in   = fopen("a.txt", "r");       //@ R153
    FILE* copy = in;

    (void)freopen("a.txt", "w", copy);      //@ R153
    (void)fputs("x", in);                   //@ R153
    (void)fclose(in);                       //@ R153
}

static void freopened_through_an_assigned_copy(void);
static void freopened_through_an_assigned_copy(void)
{
    FILE* in   = fopen("a.txt", "r");       //@ R153
    FILE* copy = NULL;

    copy = in;
    (void)freopen("a.txt", "a", copy);      //@ R153
    (void)fputs("x", in);                   //@ R153
    (void)fclose(in);                       //@ R153
}

static void freopened_through_a_member(void);
static void freopened_through_a_member(void)
{
    struct stream_holder holder;
    FILE*                in = fopen("a.txt", "r"); //@ R153

    holder.stream = in;
    (void)freopen("a.txt", "w", holder.stream);    //@ R153
    (void)fputs("x", in);                          //@ R153
    (void)fclose(in);                              //@ R153
}
