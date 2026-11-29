/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_for_nested.c
* Description: Compliant case for MISRA C:2025 Rule 14.2 (R028).
********************************************************************************
*/

/* R028 compliant: nested loops with distinct counters; neither counter is
   modified outside its own for clauses. */
static int grid_sum(const int *m, int rows, int cols); //@ R207 R207 R207 R207
static int grid_sum(const int *m, int rows, int cols) //@ R207 R207 R207 R207
{
    int total = 0;                          //@ R207
    int i;                                  //@ R207
    int j;                                  //@ R207
    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            total = total + m[(i * cols) + j];
        }
    }
    return total;
}
