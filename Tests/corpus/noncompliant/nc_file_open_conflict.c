/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_file_open_conflict.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.3 (R176).
********************************************************************************
*/

/* R176 (22.3) — one file open for reading and for writing at the same time, through two
   streams the same block opens.

   Each stream buffers separately, so what is written through one may or may not be visible
   through the other, and the Standard does not say which.

   R153 (21.6) rides along on every call here — that rule forbids the input/output
   functions of <stdio.h> outright, and this rule is about two of them. */

#include <stdio.h>

static void read_and_write_at_once(void);
static void read_and_write_at_once(void)
{
    FILE* in  = fopen("config.txt", "r");   //@ R153
    FILE* out = fopen("config.txt", "w");   //@ R153 R176

    (void)fclose(in);                       //@ R153
    (void)fclose(out);                      //@ R153
}

/* The order does not matter: a writer opened first and a reader second is the same
   conflict. */
static void write_then_read(void);
static void write_then_read(void)
{
    FILE* out = fopen("log.txt", "a");      //@ R153
    FILE* in  = fopen("log.txt", "r");      //@ R153 R176

    (void)fclose(out);                      //@ R153
    (void)fclose(in);                       //@ R153
}

/* An update mode both reads and writes, so two of them on one file conflict with each
   other. */
static void two_update_streams(void);
static void two_update_streams(void)
{
    FILE* first  = fopen("data.bin", "r+b");    //@ R153
    FILE* second = fopen("data.bin", "r+b");    //@ R153 R176

    (void)fclose(first);                    //@ R153
    (void)fclose(second);                   //@ R153
}

/* Closing a different stream does not end this one's open. */
static void closed_the_wrong_one(void);
static void closed_the_wrong_one(void)
{
    FILE* in    = fopen("table.csv", "r");  //@ R153
    FILE* other = fopen("other.csv", "r");  //@ R153

    (void)fclose(other);                    //@ R153

    FILE* out = fopen("table.csv", "w");    //@ R153 R176

    (void)fclose(in);                       //@ R153
    (void)fclose(out);                      //@ R153
}

/* Positioned through a library function that keeps nothing, the first stream is still open
   when the second is opened. */
static void positioned_then_written(void);
static void positioned_then_written(void)
{
    FILE* in = fopen("table.csv", "r");     //@ R153

    (void)fseek(in, 0L, SEEK_END);          //@ R153

    FILE* out = fopen("table.csv", "w");    //@ R153 R176

    (void)fclose(out);                      //@ R153
    (void)fclose(in);                       //@ R153
}
