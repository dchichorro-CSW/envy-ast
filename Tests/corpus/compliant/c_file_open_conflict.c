/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_file_open_conflict.c
* Description: Compliant case for MISRA C:2025 Rule 22.3 (R176).
********************************************************************************
*/

/* R176 (22.3) compliant: no file is ever open for reading and for writing at once.

   Opening a file several times for reading alone is expressly permitted, which is the
   second function; the first closes the reader before the writer is opened, and the third
   opens two different files.

   R153 (21.6) rides along on every call — that rule forbids the input/output functions of
   <stdio.h> outright. */

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

static void read_then_write_in_turn(void);
static void read_then_write_in_turn(void)
{
    FILE* in = fopen("config.txt", "r");    //@ R153

    (void)fclose(in);                       //@ R153

    FILE* out = fopen("config.txt", "w");   //@ R153

    (void)fclose(out);                      //@ R153
}

static void two_readers(void);
static void two_readers(void)
{
    FILE* first  = fopen("table.csv", "r"); //@ R153
    FILE* second = fopen("table.csv", "rb");    //@ R153

    (void)fclose(first);                    //@ R153
    (void)fclose(second);                   //@ R153
}

static void different_files(void);
static void different_files(void)
{
    FILE* in  = fopen("input.txt", "r");    //@ R153
    FILE* out = fopen("output.txt", "w");   //@ R153

    (void)fclose(in);                       //@ R153
    (void)fclose(out);                      //@ R153
}

/* A name built at run time is not something this block can compare, so nothing is
   claimed about it either way. */
static void a_name_this_block_cannot_read(const char* chosen);
static void a_name_this_block_cannot_read(const char* chosen)
{
    FILE* in  = fopen(chosen, "r");         //@ R153
    FILE* out = fopen(chosen, "w");         //@ R153

    (void)fclose(in);                       //@ R153
    (void)fclose(out);                      //@ R153
}

/* The first stream may already be closed when the second open is reached: closed inside an
   if, by a macro, in a branch that then returns, or by a function of the project. The scan
   holds a stream only while it is open on every path, and each of these was reported before
   the review of 2026-10-16. */
#define RELEASE_STREAM(stream) \
    do                         \
    {                          \
        (void)fclose(stream);  \
        (stream) = NULL;       \
    } while (false)

static void consume_and_close(FILE* stream);

static void closed_if_it_opened(void);
static void closed_if_it_opened(void)
{
    FILE* in = fopen("table.csv", "r");     //@ R153

    if (in != NULL)
    {
        (void)fclose(in);                   //@ R153
    }

    FILE* out = fopen("table.csv", "w");    //@ R153

    (void)fclose(out);                      //@ R153
}

static void closed_by_a_macro(void);
static void closed_by_a_macro(void)
{
    FILE* in = fopen("table.csv", "r");     //@ R153

    RELEASE_STREAM(in);                     //@ R153

    FILE* out = fopen("table.csv", "w");    //@ R153

    (void)fclose(out);                      //@ R153
}

static int32_t closed_where_it_returns(void);
static int32_t closed_where_it_returns(void)
{
    FILE* in  = fopen("table.csv", "r");    //@ R153
    FILE* out = NULL;

    if (in != NULL)
    {
        (void)fclose(in);                   //@ R153
        return 1;
    }

    out = fopen("table.csv", "w");          //@ R153
    (void)fclose(out);                      //@ R153

    return 0;
}

static void closed_by_the_project(void);
static void closed_by_the_project(void)
{
    FILE* in = fopen("table.csv", "r");     //@ R153

    consume_and_close(in);

    FILE* out = fopen("table.csv", "w");    //@ R153

    (void)fclose(out);                      //@ R153
}
