/* R008 non-compliant: a declaration precedes the first label. */
static int lookup(int x);                   //@ R207 R207
static int lookup(int x)                    //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x) //@ R008
    {
        int y;   //@ R051 R207
        case 0:  y = 1; r = y; break;
        default: r = 20; break;
    }
    return r;
}
