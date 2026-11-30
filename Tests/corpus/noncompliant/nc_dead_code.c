/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: nc_dead_code.c
* Description: Non-compliant case for MISRA C:2025 Rule 2.2 (R052).
********************************************************************************
*/

/* R052 non-compliant: an operation that is executed and whose removal would change
   nothing. Each of these computes a value and discards it, which is almost always an
   operator left out — and a compiler is free to remove the statement, so what runs
   and what was written drift apart. */
static int g_total;                         //@ R207

static int accumulate(int step, int limit); //@ R207 R207 R207
static int accumulate(int step, int limit)  //@ R207 R207 R207
{
    int total = 0;                          //@ R207

    /* '+' where '+=' was meant. */
    total + step; //@ R052

    /* '==' where '=' was meant. */
    total == limit; //@ R052

    /* A comparison of two objects, computing a value nothing reads. */
    g_total < limit; //@ R052

    /* A subscript that reads an element and does nothing with it. */
    total = total + step;

    return total;
}
