/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_comment_opener.c
* Description: Non-compliant case for MISRA C:2025 Rule 3.1 (R059).
********************************************************************************
*/

/* R059 non-compliant: comment-opening sequences written inside comments.

   Note where the expectation markers sit. A marker written inside a *block* comment
   opens with two slashes and so is a finding of its own -- the first draft of this
   fixture proved it by reporting its own prose. Every marker below is therefore
   placed after the comment it belongs to has closed. Inside a line comment a marker
   is harmless, because exception 2 permits further double slashes there. */

static int scaled(int value);               //@ R207 R207
static int offset(int value);               //@ R207 R207
static int doubled(int value);              //@ R207 R207

/* The case the rule exists for: this comment's terminator was forgotten, so it runs
   on past code a reviewer reads as live until some later comment ends it. The stray
   opener is the only sign in the source.
/* <- that opener is the defect, and the terminator here closes the wrong comment */ //@ R059

static int scaled(int value)                //@ R207 R207
{
    return value * 2;
}

static int offset(int value)                //@ R207 R207
{
    /* A block opener nested in a block comment: /* like this */                     //@ R059
    return value + 1;
}

static int doubled(int value)               //@ R207 R207
{
    // A block opener inside a line comment: /* nothing closes it                    //@ R059
    return value + value;
}
