/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_assign_conditional.c
* Description: Compliant case for MISRA C:2025 Rule 13.4 (R119).
********************************************************************************
*/

/* R119 compliant: a conditional operator hands on the value of whichever branch
   it took, so when the conditional itself is a statement both branches are
   discarded and neither assignment is flagged. Nesting the same idea through
   parentheses and a comma must not change the answer either.

   R096 (10.1) is expected on the first line and is not this file's subject: the
   controlling operand of a conditional operator is interpreted as a truth value, so
   the rule's table requires it to be essentially Boolean, and 'flag' is an int. */
static void choose(int *a, int flag, int n); //@ R207 R207 R207
static void choose(int *a, int flag, int n) //@ R207 R207 R207
{
    int i;                                  //@ R207

    flag ? (a[0] = n) : (a[1] = n);          //@ R096

    ((a[2] = n));

    i = 0, a[3] = i;   //@ R045
}
