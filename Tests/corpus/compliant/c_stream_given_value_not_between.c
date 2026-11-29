/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stream_given_value_not_between.c
* Description: Compliant case for MISRA C:2025 Rule 22.4 (R177).
********************************************************************************
*/

/* R177 (22.4) compliant: a stream opened for reading is given a value, and a function of
   the project it is handed to may reopen it for writing -- this one does -- on some way to
   the write that the value does not stand on. The value is given before the call; in the
   other branch of an if; in a case of a switch whose other case holds the write; and
   before a loop that holds the call and the write. Since 2026-10-18 a value given on every
   way from the call to the write makes the write reach a stream the call never saw; none
   of these is such a value, and the write is not reported. Each write here is to the
   stream the call reopened for appending.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call; this
   file is compliant with 22.4, which is what it is here to show. */

#include <stdint.h>
#include <stdio.h>

static void reopen_for_append(FILE* stream);
static void reopen_for_append(FILE* stream)
{
    (void)freopen("data.txt", "a", stream);     //@ R153
}

static void value_before_the_call(void);
static void value_before_the_call(void)
{
    FILE* in = NULL;

    in = fopen("data.txt", "r");                //@ R153
    reopen_for_append(in);
    (void)fputs("x", in);                       //@ R153
    (void)fclose(in);                           //@ R153
}

static void value_in_the_other_branch(int32_t fresh);
static void value_in_the_other_branch(int32_t fresh)
{
    FILE* in = fopen("data.txt", "r");          //@ R153

    reopen_for_append(in);
    if (fresh != 0)
    {
        (void)fclose(in);                       //@ R153
        in = fopen("b.txt", "r");               //@ R153
        (void)fgetc(in);                        //@ R153
    }
    else
    {
        (void)fputs("x", in);                   //@ R153
    }
    (void)fclose(in);                           //@ R153
}

static void value_in_another_case(int32_t mode);
static void value_in_another_case(int32_t mode)
{
    FILE* in = fopen("data.txt", "r");          //@ R153

    reopen_for_append(in);
    switch (mode)
    {
        case 0:
            (void)fclose(in);                   //@ R153
            in = fopen("b.txt", "r");           //@ R153
            (void)fgetc(in);                    //@ R153
            break;
        default:
            (void)fputs("x", in);               //@ R153
            break;
    }
    (void)fclose(in);                           //@ R153
}

static void value_before_the_loop(void);
static void value_before_the_loop(void)
{
    FILE*    in   = NULL;
    uint32_t pass = 0U;

    in = fopen("data.txt", "r");                //@ R153
    for (pass = 0U; pass < 2U; ++pass)
    {
        reopen_for_append(in);
        (void)fputs("x", in);                   //@ R153
    }
    (void)fclose(in);                           //@ R153
}
