/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stream_library_reads.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.4 (R177).
********************************************************************************
*/

/* R177 (22.4) non-compliant: a stream opened for reading is handed to Standard Library
   functions before the write -- functions that only read through it, ask after it,
   position it, or close it. None of them can reopen it, so the read-only claim stands at
   the write, as it did before 2026-10-18; only a function of the project ends it. fclose
   is one of these: what the variable holds after it is a value given later, which the
   claim judges as it judges every value.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call too. */

#include <stdint.h>
#include <stdio.h>

static void written_after_reads(void);
static void written_after_reads(void)
{
    char    line[ 16 ] = { 0 };
    uint8_t bytes[ 4 ] = { 0 };
    FILE*   in         = fopen("settings.txt", "r");    //@ R153

    (void)fgets(line, 16, in);                          //@ R153
    (void)fread(bytes, 1U, 4U, in);                     //@ R153
    (void)fgetc(in);                                    //@ R153
    (void)fputs("x", in);                               //@ R153 R177
    (void)fclose(in);                                   //@ R153
}

static void written_after_queries(void);
static void written_after_queries(void)
{
    FILE*   in    = fopen("settings.txt", "rb");        //@ R153
    int32_t ended = feof(in);                           //@ R153

    if ((ended == 0) && (ferror(in) == 0))              //@ R153
    {
        clearerr(in);                                   //@ R153
        (void)fputc((int32_t)'x', in);                  //@ R153 R177
    }
    (void)fclose(in);                                   //@ R153
}

static void written_after_positioning(void);
static void written_after_positioning(void)
{
    FILE* in = fopen("settings.txt", "r");              //@ R153

    (void)fseek(in, 0L, SEEK_END);                      //@ R153
    rewind(in);                                         //@ R153
    (void)fprintf(in, "%d", 0);                         //@ R153 R177
    (void)fclose(in);                                   //@ R153
}

static void written_after_closing_and_reopening(void);
static void written_after_closing_and_reopening(void)
{
    FILE* in = fopen("first.txt", "r");                 //@ R153

    (void)fclose(in);                                   //@ R153
    in = fopen("second.txt", "rb");                     //@ R153
    (void)fwrite("abc", 1U, 3U, in);                    //@ R153 R177
    (void)fclose(in);                                   //@ R153
}
