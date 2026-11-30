/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_use_after_close.c
* Description: Compliant case for MISRA C:2025 Rule 22.6 (R179).
********************************************************************************
*/

/* R179 compliant: the stream pointer is not touched after the close, or it is given a
   new value first. Reopening ends the question — what the variable holds then is a
   fresh stream, not the closed one.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call; this
   file is compliant with 22.6, which is what it is here to show. */

#include <stdint.h>
#include <stdio.h>

static void close_and_stop(void);
static void close_and_stop(void)
{
    FILE* fp = fopen("tmp", "w");       //@ R153

    (void)fputs("text", fp);            //@ R153
    (void)fclose(fp);                   //@ R153
}

static void close_then_reopen(void);
static void close_then_reopen(void)
{
    FILE* fp = fopen("tmp", "w");       //@ R153

    (void)fclose(fp);                   //@ R153

    fp = fopen("tmp", "r");             //@ R153

    (void)fgetc(fp);                    //@ R153
    (void)fclose(fp);                   //@ R153
}

static void two_independent_streams(void);
static void two_independent_streams(void)
{
    FILE* first  = fopen("one", "w");   //@ R153
    FILE* second = fopen("two", "w");   //@ R153

    (void)fclose(first);                //@ R153

    /* Closing one says nothing about the other. */
    (void)fputs("text", second);        //@ R153
    (void)fclose(second);               //@ R153
}

static int32_t reopen_inside_a_branch(int32_t again);
static int32_t reopen_inside_a_branch(int32_t again)
{
    FILE*   fp = fopen("one", "r");     //@ R153
    int32_t c  = 0;

    c = fgetc(fp);                      //@ R153
    (void)fclose(fp);                   //@ R153

    /* The reopen and every use of the new stream are inside the branch below, so
       from the enclosing block they all sit in one statement together with the
       assignment. Judged after that statement rather than during it, each of them
       reads as a use of the stream closed above — which is how ten findings of a
       *Mandatory* rule appeared on musl's /etc/group lookup, where the file is
       closed and then reopened from the name-service cache. */
    if (again != 0)
    {
        fp = fopen("two", "r");         //@ R153

        c += fgetc(fp);                 //@ R153
        (void)fclose(fp);               //@ R153
    }

    return c;
}
