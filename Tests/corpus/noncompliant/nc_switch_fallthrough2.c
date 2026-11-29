/* R010 non-compliant: the default clause has no terminating break. */
static int pick(int x);                     //@ R207 R207
static int pick(int x)                      //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        case 1:  r = 1; break;
        default: r = 9; //@ R010
    }
    return r;
}
