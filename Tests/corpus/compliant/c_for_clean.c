/* R028 compliant: the counter is controlled only by the for clauses. */
static int sum(const int *a, int n);        //@ R207 R207 R207
static int sum(const int *a, int n)         //@ R207 R207 R207
{
    int total = 0;                          //@ R207
    int i;                                  //@ R207
    for (i = 0; i < n; i++)
    {
        total = total + a[i];
    }
    return total;
}
