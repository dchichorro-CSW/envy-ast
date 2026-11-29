/* R027 compliant: an integer loop counter. */
static int sum_ints(int n);                 //@ R207 R207
static int sum_ints(int n)                  //@ R207 R207
{
    int total = 0;                          //@ R207
    int i;                                  //@ R207
    for (i = 0; i < n; i++)
    {
        total = total + i;
    }
    return total;
}
