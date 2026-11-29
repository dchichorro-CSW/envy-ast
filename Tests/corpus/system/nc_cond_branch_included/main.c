/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: main.c
* Description: Source file of the whole-program case nc_cond_branch_included.
********************************************************************************
*/

/* R148 non-compliant: an #if and its #endif in this file, and a branch of the same
   conditional written in a header included between them.

   The compiler keeps each file's conditionals to itself, so it reports only that the
   branch in the header has no #if -- which is also what it says of a stray #else with no
   #if anywhere, a plain syntax error the declined Dir 2.1 covers. What makes these the
   rule's is the includer: each header is read inside a conditional this file opens
   before the #include and closes after it. The finding is the branch, the directive in
   the wrong file. None of the three headers is guarded, so Dir 4.10 is reported where
   each is included. */
#include <stdint.h>

#define CB_ON 1

#if CB_ON
#include "else_part.h"                                  //@ R210
#endif

#if CB_ON
#include "elif_part.h"                                  //@ R210
#endif

#ifdef CB_ON
#include "else_again.h"                                 //@ R210
#endif

int main(void)
{
    return CB_ON;
}
