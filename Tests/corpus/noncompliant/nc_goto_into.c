/* R004 non-compliant: goto jumps forward INTO a nested block. */
static int process(int x);                  //@ R207 R207
static int process(int x)                   //@ R207 R207
{
    int r = 0;                              //@ R207
    goto inside; //@ R002 R004
    {
inside:
        r = x;
    }
    return r;
}
