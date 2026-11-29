/* R013 non-compliant: a switch with only a default clause. */
static int passthrough(int x);              //@ R207 R207
static int passthrough(int x)               //@ R207 R207
{
    int r = x;                              //@ R207
    switch (x) //@ R013
    {
        default: r = 0; break;
    }
    return r;
}
