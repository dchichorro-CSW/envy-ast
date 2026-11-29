/* R004 non-compliant: goto jumps forward into an if block. */
static int guard(int x);                    //@ R207 R207
static int guard(int x)                     //@ R207 R207
{
    int r = 0;                              //@ R207
    goto target; //@ R002 R004
    if (x > 0)   //@ R051
    {
target:
        r = 1;
    }
    return r;
}
