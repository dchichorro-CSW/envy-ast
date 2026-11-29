/* R029 non-compliant: a while whose condition is always false (dead body). */
static int never_runs(int n);               //@ R207 R207
static int never_runs(int n)   //@ R057 R207 R207
{
    int total = 0;                          //@ R207
    int i = 0;                              //@ R207
    while (0 == 1)   //@ R029
    {
        total = total + i;   //@ R051
        i = i + 1;
    }
    return total;
}
