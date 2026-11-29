/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_ppdir_valid_skipped.c
* Description: Compliant case for MISRA C:2025 Rule 20.13 (R147).
********************************************************************************
*/

/* R147 compliant: every line beginning with '#' in the excluded region forms a
   valid preprocessing directive, so the exclusion covers exactly what was intended.

   A '#' appearing inside a comment is not a token, which the standard says
   explicitly — the lexer never sees it, so it raises nothing. */
#define MIND_THE_AST_DEFINED 2

static int pick(void);                      //@ R207
static int pick(void)                       //@ R207
{
    int x = 0;                              //@ R207

#ifndef MIND_THE_AST_DEFINED
    x = 1;
#define MIND_THE_AST_INNER 3
#undef MIND_THE_AST_INNER
#if 0
    x = 9;
#endif
    /*
    #start is not a token in a comment
     */
#else
    x = MIND_THE_AST_DEFINED;
#endif

    return x;
}
