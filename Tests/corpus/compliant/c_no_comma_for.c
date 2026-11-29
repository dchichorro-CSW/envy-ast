/* R045 compliant: a single-clause for loop, with no comma operator — the clearer
   alternative to sequencing with a comma. */
static int total(const int *a, int n);      //@ R207 R207 R207
static int total(const int *a, int n)       //@ R207 R207 R207
{
    int s = 0;                              //@ R207
    int i;                                  //@ R207
    for (i = 0; i < n; i++)
    {
        s += a[i];
    }
    return s;
}
