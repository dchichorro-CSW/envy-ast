/* R001 compliant: a switch with a compound-statement body. */
static int kind(int x);                     //@ R207 R207
static int kind(int x)                      //@ R207 R207
{
    int r;                                  //@ R207
    switch (x)
    {
        case 0:  r = 0; break;
        default: r = 1; break;
    }
    return r;
}
