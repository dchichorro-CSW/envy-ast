/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_stream_write_and_eof.c
* Description: Compliant case for MISRA C:2025 Rules 22.4 and 22.7 (R177, R180).
********************************************************************************
*/

/* R177 (22.4) and R180 (22.7) compliant.

   A stream opened for writing, for appending, or for update may be written to. The
   end-of-file value is compared against the int the library returned, unconverted,
   which is the only comparison that means what it says.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call; this
   file is compliant with 22.4 and 22.7, which is what it is here to show. */

#include <stdio.h>

static void write_to_a_writable_stream(void);
static void write_to_a_writable_stream(void)
{
    FILE* fp = fopen("tmp", "w");       //@ R153

    (void)fprintf(fp, "fine");          //@ R153
    (void)fclose(fp);                   //@ R153
}

static void write_to_an_update_stream(void);
static void write_to_an_update_stream(void)
{
    FILE* fp = fopen("tmp", "r+");      //@ R153

    (void)fputs("fine", fp);            //@ R153
    (void)fclose(fp);                   //@ R153
}

static void read_from_a_read_only_stream(void);
static void read_from_a_read_only_stream(void)
{
    FILE* fp = fopen("tmp", "r");       //@ R153
    int   ch = fgetc(fp);               //@ R153 R207

    (void)ch;
    (void)fclose(fp);                   //@ R153
}

static int compare_the_unconverted_value(void); //@ R207
static int compare_the_unconverted_value(void) //@ R207
{
    int ch = getchar();                 //@ R153 R207

    return (ch == EOF) ? 1 : 0;
}
