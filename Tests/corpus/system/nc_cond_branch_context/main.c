/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: main.c
* Description: Source file of the whole-program case nc_cond_branch_context.
********************************************************************************
*/

/* R148 non-compliant once, and the two orphaned branches it must NOT report.

   Clang says only that a branch has no #if in its own file. The branch is Rule
   20.14's when the including file opened a conditional before the #include and
   closed it after; otherwise it is either a plain syntax error -- a stray #else with
   no #if anywhere, which the declined Dir 2.1 covers -- or the far end of an #if this
   rule has already reported as unterminated. The first two headers are those two
   shapes and are not reported; the last is the third, and its one finding is the
   unterminated #if at the end of this file, not the #else in the header. None of the
   headers can be guarded, so Dir 4.10 is reported where each is included, and the
   last #include follows code, which is Rule 20.1's. */
#include <stdint.h>

#define CX_ON 1

/* A stray #else and #endif, included outside any conditional. */
#include "stray.h"                                      //@ R210

/* An #elif included after the conditional before it has closed. */
#if CX_ON
#endif
#include "after.h"                                      //@ R210

int main(void)
{
    return CX_ON;
}

/* Opened here, with its #else and #endif in the header: one construct, one finding. */
#if CX_ON                                               //@ R148
#include "tail.h"                                       //@ R210 R135
