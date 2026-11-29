/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_close_conditional_or_reached.c
* Description: Compliant case for MISRA C:2025 Rule 22.6 (R179).
********************************************************************************
*/

/* R179 (22.6) compliant: either the close may not have happened -- it sits in the right of
   &&, in an arm of ?:, in an operand sizeof does not evaluate -- or the use is reached by a
   way the block read in order does not show: a label a goto jumps to, another case of a
   switch, a variable reopened through its address, a stream reopened in the branch that
   closed it. The last four were reported on this Mandatory rule until 2026-10-16.

   Rule 21.6 bans the input/output functions outright, so R153 fires on each call; this file
   is compliant with 22.6, which is what it is here to show. */

#include <stdint.h>
#include <stdio.h>

static void reopen_into(FILE** stream);

static void closed_only_if_asked(int32_t done);
static void closed_only_if_asked(int32_t done)
{
    FILE* out = fopen("out.txt", "w");      //@ R153

    if ((done != 0) && (fclose(out) != 0))  //@ R153
    {
        return;
    }

    (void)fputs("x", out);                  //@ R153
}

static void closed_in_one_arm(int32_t done);
static void closed_in_one_arm(int32_t done)
{
    FILE*   out    = fopen("out.txt", "w"); //@ R153
    int32_t result = (done != 0) ? fclose(out) : 0; //@ R153

    (void)result;
    (void)fputs("x", out);                  //@ R153
}

static int32_t cleaned_up_at_a_label(int32_t fail);
static int32_t cleaned_up_at_a_label(int32_t fail)
{
    FILE* out = fopen("out.txt", "w");      //@ R153

    if (fail != 0)
    {
        goto failed;                        //@ R002
    }

    (void)fclose(out);                      //@ R153
    return 0;

failed:
    if (out != NULL)
    {
        (void)fclose(out);                  //@ R153
    }
    return 1;
}

static void closed_in_another_case(int32_t which);
static void closed_in_another_case(int32_t which)
{
    FILE*   out   = fopen("out.txt", "w");  //@ R153
    int32_t count = 0;

    switch (which)
    {
    case 1:
        count = 1;
        (void)fclose(out);                  //@ R153
        break;
    case 2:
        (void)fputs("x", out);              //@ R153
        (void)fclose(out);                  //@ R153
        break;
    default:
        break;
    }

    (void)count;
}

static void reopened_through_its_address(void);
static void reopened_through_its_address(void)
{
    FILE* out = fopen("out.txt", "w");      //@ R153

    (void)fclose(out);                      //@ R153
    reopen_into(&out);

    (void)fputs("x", out);                  //@ R153
}

static void reopened_where_it_closed(void);
static void reopened_where_it_closed(void)
{
    FILE* out = fopen("out.txt", "w");      //@ R153

    if (fclose(out) == 0)                   //@ R153
    {
        out = fopen("out.txt", "a");        //@ R153
    }

    (void)fputs("x", out);                  //@ R153
}

/* sizeof does not evaluate its operand, so nothing is closed. */
static void named_only_in_sizeof(void);
static void named_only_in_sizeof(void)
{
    FILE*        out  = fopen("out.txt", "w");  //@ R153
    const size_t size = sizeof(fclose(out));    //@ R153 R121

    (void)size;
    (void)fputs("x", out);                      //@ R153
}

/* After the close, the pointer named only where sizeof does not evaluate it reads nothing of
   the stream: the review of 2026-10-16 found the first of these reported. */
static size_t size_of_the_pointer_afterwards(void);
static size_t size_of_the_pointer_afterwards(void)
{
    FILE* out = fopen("out.txt", "w");      //@ R153

    (void)fclose(out);                      //@ R153

    return sizeof(out);
}

static size_t size_of_the_pointer_assigned(void);
static size_t size_of_the_pointer_assigned(void)
{
    FILE*  out  = fopen("out.txt", "w");    //@ R153
    size_t size = 0U;

    (void)fclose(out);                      //@ R153
    size = sizeof(out);

    return size;
}

static size_t size_of_the_pointer_in_the_branch(void);
static size_t size_of_the_pointer_in_the_branch(void)
{
    FILE*  out  = fopen("out.txt", "w");    //@ R153
    size_t size = 0U;

    if (fclose(out) != 0)                   //@ R153
    {
        size = sizeof(out);
    }

    return size;
}
