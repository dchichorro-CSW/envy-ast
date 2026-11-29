/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_stream_write_and_eof.c
* Description: Non-compliant case for MISRA C:2025 Rules 22.4 and 22.7 (R177, R180).
********************************************************************************
*/

/* R177 (22.4) and R180 (22.7), which the same file can show because both are about
   using a stream in a way the Standard does not define.

   R177: writing to a stream opened for reading only. The first case is the standard's
   own example.
   R180: comparing the end-of-file value against a value that has been converted since
   the library returned it — the classic 'char ch = getchar()'. Once converted, a valid
   character can compare equal to it.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call too. */

#include <stdio.h>

static void write_to_a_read_only_stream(void);
static void write_to_a_read_only_stream(void)
{
    FILE* fp = fopen("tmp", "r");       //@ R153

    (void)fprintf(fp, "what happens now?");   //@ R153 R177
    (void)fclose(fp);                   //@ R153
}

static void write_to_a_binary_read_only_stream(void);
static void write_to_a_binary_read_only_stream(void)
{
    FILE* fp = fopen("tmp", "rb");      //@ R153

    (void)fputs("text", fp);            //@ R153 R177
    (void)fclose(fp);                   //@ R153
}

static int compare_a_converted_value(void); //@ R207
static int compare_a_converted_value(void)  //@ R207
{
    char ch = (char)getchar();          //@ R153

    return (ch == EOF) ? 1 : 0;         //@ R099 R180
}

static int compare_a_narrowed_value(void);  //@ R207
static int compare_a_narrowed_value(void)   //@ R207
{
    short code = (short)getchar();      //@ R153 R207

    return (EOF != code) ? 1 : 0;       //@ R180
}
