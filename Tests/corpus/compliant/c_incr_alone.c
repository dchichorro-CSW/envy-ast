/*
********************************************************************************
* © Iaroslav Zaikin, 2026
*
* Name: c_incr_alone.c
* Description: Compliant case for MISRA C:2025 Rule 13.3 (R118).
********************************************************************************
*/

/* R118 compliant: an increment or decrement that is the only side effect of its
   full expression. The object it updates may be reached through a subscript, a
   member or a pointer — none of those is itself a side effect.

   The three clauses of a for statement are separate full expressions, so an
   ordinary counted loop is compliant: 'i = 0' and 'i++' each carry exactly one. */
struct Point
{
    int x;                                  //@ R207
};

static void step(int *p, struct Point *q, int *a, int n); //@ R207 R207 R207
static void step(int *p, struct Point *q, int *a, int n) //@ R207 R207 R207
{
    int i;                                  //@ R207
    int left = n;                           //@ R207

    (*p)++;
    ++(*p);
    a[n]++;
    q->x++;

    for (i = 0; i < n; i++)
    {
        a[i] = i;
    }

    while (left-- > 0)
    {
        a[0] = left;
    }
}
