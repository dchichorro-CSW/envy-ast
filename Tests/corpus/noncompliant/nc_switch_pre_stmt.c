/* R008 non-compliant: a statement appears before the first case label. */
static int classify(int x);                 //@ R207 R207
static int classify(int x)                  //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x) //@ R008
    {
        r = 1;   //@ R051
        case 0:  r = 10; break;
        default: r = 20; break;
    }
    return r;
}
