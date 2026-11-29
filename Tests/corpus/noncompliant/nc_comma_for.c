/* R045 non-compliant: a comma operator in the first clause of a for statement. */
static int sum_to(const int *a, int limit); //@ R207 R207 R207
static int sum_to(const int *a, int limit)  //@ R207 R207 R207
{
    int s = 0;                              //@ R207
    int i;                                  //@ R207
    int n;                                  //@ R207
    for (i = 0, n = limit; i < n; i++)   //@ R045
    {
        s += a[i];
    }
    return s;
}
