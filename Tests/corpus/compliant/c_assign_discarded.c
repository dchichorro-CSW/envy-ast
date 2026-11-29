/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_assign_discarded.c
* Description: Compliant case for MISRA C:2025 Rule 13.4 (R119).
********************************************************************************
*/

/* R119 compliant: every assignment here is written for its effect and its value
   goes nowhere. The positions that discard a value are all covered — a statement
   in a block, the initialising and updating clauses of a for statement, the left
   operand of a comma, and a parenthesised statement.

   'i = 0, j = n' is the pattern that must not be flagged: the comma yields the
   value of 'j = n', but the comma itself sits in a discarded position, so that
   value is discarded after all. (The comma operator is R045's concern.) */
static void arrange(int *a, int n);         //@ R207 R207
static void arrange(int *a, int n)          //@ R207 R207
{
    int i;                                  //@ R207
    int j;                                  //@ R207

    i = 0;
    i += n;
    (i) = n;

    for (i = 0, j = n; i < j; i++)   //@ R045
    {
        a[i] = j;
    }

    for (i = 0; i < n; i = i + 2)
    {
        a[i] = 0;
    }
}
