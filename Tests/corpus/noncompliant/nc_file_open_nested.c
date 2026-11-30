/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_file_open_nested.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.3 (R176).
********************************************************************************
*/

/* R176 (22.3) non-compliant: a file the block already has open, opened again inside a branch,
   a loop or a nested block of the same block, one stream reading and the other writing. On
   every path into the branch the first stream is still open -- including the branch a
   successful open chooses, 'if ( f != NULL )'.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call too. */

#include <stdint.h>
#include <stdio.h>

static void reader_inside_a_branch(int32_t verify);
static void reader_inside_a_branch(int32_t verify)
{
    FILE* out = fopen("journal.dat", "w");      //@ R153

    if (verify != 0)
    {
        FILE* in = fopen("journal.dat", "r");   //@ R153 R176

        (void)fclose(in);                       //@ R153
    }

    (void)fclose(out);                          //@ R153
}

static void reader_in_a_loop(void);
static void reader_in_a_loop(void)
{
    FILE*   out  = fopen("journal.dat", "a");   //@ R153
    int32_t pass = 0;

    for (pass = 0; pass < 3; pass++)
    {
        FILE* in = fopen("journal.dat", "rb");  //@ R153 R176

        (void)fclose(in);                       //@ R153
    }

    (void)fclose(out);                          //@ R153
}

static void writer_once_the_reader_opened(void);
static void writer_once_the_reader_opened(void)
{
    FILE* in = fopen("journal.dat", "r");       //@ R153

    if (in != NULL)
    {
        FILE* out = fopen("journal.dat", "w");  //@ R153 R176

        (void)fclose(out);                      //@ R153
    }

    if (in != NULL)
    {
        (void)fclose(in);                       //@ R153
    }
}

static void writer_in_a_switch(int32_t mode);
static void writer_in_a_switch(int32_t mode)
{
    FILE* in = fopen("journal.dat", "r");       //@ R153

    switch (mode)
    {
    case 1:
    {
        FILE* out = fopen("journal.dat", "w+"); //@ R153 R176

        (void)fclose(out);                      //@ R153
        break;
    }
    default:
        break;
    }

    (void)fclose(in);                           //@ R153
}

/* Read, tested or positioned through a library function that keeps nothing, the first stream
   is still open on every path, and so is still a conflict: a stream is let go of only by what
   could close it. */
static void writer_after_a_read(int32_t append);
static void writer_after_a_read(int32_t append)
{
    uint8_t buffer[4];
    FILE*   in = fopen("journal.dat", "rb");    //@ R153

    (void)fread(buffer, 1U, 4U, in);            //@ R153

    if (append != 0)
    {
        FILE* out = fopen("journal.dat", "ab"); //@ R153 R176

        (void)fclose(out);                      //@ R153
    }

    (void)fclose(in);                           //@ R153
}

static void writer_behind_an_error_test(void);
static void writer_behind_an_error_test(void)
{
    FILE* in = fopen("journal.dat", "r");       //@ R153

    if (ferror(in) == 0)                        //@ R153
    {
        FILE* out = fopen("journal.dat", "w");  //@ R153 R176

        (void)fclose(out);                      //@ R153
    }

    (void)fclose(in);                           //@ R153
}
