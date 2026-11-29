/* R004 non-compliant: goto jumps forward into a loop body. */
static int run(int n);                      //@ R207 R207
static int run(int n)                       //@ R207 R207
{
    int s = 0;                              //@ R207
    goto inside; //@ R002 R004
    while (n > 0)
    {
inside:
        s = s + n;
        n = n - 1; //@ R021
    }
    return s;
}
