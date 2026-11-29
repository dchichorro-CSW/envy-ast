/* R011/R012/R013 compliant: default present, last, with two case clauses. */
static int full(int x);                     //@ R207 R207
static int full(int x)                      //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        case 0:  r = 1; break;
        case 1:  r = 2; break;
        default: r = 9; break;
    }
    return r;
}
