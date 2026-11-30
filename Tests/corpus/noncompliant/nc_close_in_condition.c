/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_close_in_condition.c
* Description: Non-compliant case for MISRA C:2025 Rule 22.6 (R179).
********************************************************************************
*/

/* R179 (22.6) non-compliant: the stream is closed by a call that is not a statement of its
   own -- in an if's condition, an initialiser, the right of an assignment -- and its pointer
   is used afterwards. fclose disassociates the stream whatever it returns, so a close
   written to check its result has closed it just as surely; a use in the branches of that
   same if, and in the body of a while or a switch whose condition closed it, comes after the
   close as well.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call too. */

#include <stdint.h>
#include <stdio.h>

static int32_t checked_close_then_write(void);
static int32_t checked_close_then_write(void)
{
    FILE*   out    = fopen("out.txt", "w"); //@ R153
    int32_t result = 0;

    if (fclose(out) != 0)                   //@ R153
    {
        result = -1;
    }

    (void)fputs("late", out);               //@ R153 R179

    return result;
}

static int32_t stored_result_then_rewind(void);
static int32_t stored_result_then_rewind(void)
{
    FILE*   out    = fopen("out.txt", "w"); //@ R153
    int32_t result = 0;

    result = fclose(out);                   //@ R153
    rewind(out);                            //@ R153 R179

    return result;
}

static int32_t initialised_from_the_close(void);
static int32_t initialised_from_the_close(void)
{
    FILE*         out    = fopen("out.txt", "w"); //@ R153
    const int32_t result = fclose(out);           //@ R153

    return (ferror(out) != 0) ? result : 0;       //@ R153 R179
}

/* Both branches of the if run after its condition closed the stream. */
static void used_in_the_branches(void);
static void used_in_the_branches(void)
{
    FILE* out = fopen("out.txt", "w");      //@ R153

    if (fclose(out) == 0)                   //@ R153
    {
        (void)fflush(out);                  //@ R153 R179
    }
    else
    {
        (void)fputs("failed", out);         //@ R153 R179
    }
}

/* The body of a while and of a switch run after the condition that closed the stream, and
   so does the one branch of an if with no else. */
static void used_in_the_loop_body(void);
static void used_in_the_loop_body(void)
{
    FILE* out = fopen("out.txt", "w");      //@ R153

    while (fclose(out) != 0)                //@ R153
    {
        (void)fputs("retry", out);          //@ R153 R179
    }
}

static int32_t used_in_a_case(void);
static int32_t used_in_a_case(void)
{
    FILE*   out    = fopen("out.txt", "w"); //@ R153
    int32_t result = 0;

    switch (fclose(out))                    //@ R153
    {
    case 0:
        result = ferror(out);               //@ R153 R179
        break;
    default:
        result = -1;
        break;
    }

    return result;
}

static int32_t used_when_the_close_failed(void);
static int32_t used_when_the_close_failed(void)
{
    FILE*   out    = fopen("out.txt", "w"); //@ R153
    int32_t result = 0;

    if (fclose(out) != 0)                   //@ R153
    {
        result = ferror(out);               //@ R153 R179
    }

    return result;
}
