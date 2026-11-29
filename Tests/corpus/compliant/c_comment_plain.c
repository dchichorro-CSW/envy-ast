/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_comment_plain.c
* Description: Compliant case for MISRA C:2025 Rules 3.1 and 3.2 (R059, R060).
********************************************************************************
*/

/* R059 / R060 compliant: the exceptions Rule 3.1 grants, and ordinary comments.

   Two things here would be reported by a detector that just searched for two slashes
   inside a comment. A URI's double slash is permitted by exception 1 -- the example
   suite lives at https://gitlab.com/MISRA/MISRA-C/MISRA-C-2012 -- and a line comment
   may hold as many further double slashes as it likes by exception 2.

   Note also that a block comment ends with a slash, and a line comment may end with
   one; neither is a splice, and neither is an opener. */

static int scaled(int value);               //@ R207 R207
static int offset(int value);               //@ R207 R207

static int scaled(int value)                //@ R207 R207
{
    // A line comment // with further // double slashes, permitted by exception 2.
    // See https://example.invalid/spec for the scaling factor -- also permitted.
    return value * 2;
}

static int offset(int value)                //@ R207 R207
{
    /* An ordinary block comment. It may mention a URI too:
       https://example.invalid/notes -- the colon before the slashes is what makes
       it a scheme rather than a stray comment opener.

       And a file URI, which is the case that caught the first cut of this detector.
       The file scheme has an empty authority, so it is written with THREE slashes:
       file:///home/fred/data.db
       Stepping over only the first pair leaves the third slash starting a fresh
       double slash with no colon before it, and the URI is reported. SQLite's
       documentation comments contain exactly this line. */
    return value + 1;   // a trailing line comment ending in a slash: /
}
