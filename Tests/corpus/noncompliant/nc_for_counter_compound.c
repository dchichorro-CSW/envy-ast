/* R028 non-compliant: the counter is advanced by a compound assign in the body. */
static void process(int n);                 //@ R207
static void process(int n)                  //@ R207
{
    int i;                                  //@ R207
    for (i = 0; i < n; i++)   //@ R028
    {
        i += 2;
    }
}
