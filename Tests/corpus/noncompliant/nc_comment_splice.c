/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_comment_splice.c
* Description: Non-compliant case for MISRA C:2025 Rule 3.2 (R060).
********************************************************************************
*/

/* R060 non-compliant: line comments continued by splicing.

   Splicing happens in translation phase 2, before comments are recognised at all, so
   the line after the backslash is swallowed by the comment above it. The source still
   reads as code, correctly indented, and review reads it as code too.

   Both cases below still compile once the line is swallowed, which is exactly what
   lets the defect survive: nothing fails, the program just does less than it says.

   The markers sit before the backslash, because anything after it would land on the
   spliced line instead. A marker inside a line comment is otherwise harmless -- a
   line comment may hold further double slashes by Rule 3.1's second exception. */

static int counted(int value);              //@ R207 R207
static int guarded(int value);              //@ R207 R207

static int counted(int value)               //@ R207 R207
{
    int total = 0;                          //@ R207

    total = value;              /* the line below is meant to add to it */
    total = total + 1;          // running total                   //@ R060 \
    total = total + 100;

    return total;
}

static int guarded(int value)               //@ R207 R207
{
    int result = 0;                         //@ R207

    result = value;             // clamp the result                //@ R060 \
    if (result > 10)
    {
        result = 10;
    }

    return result;
}
