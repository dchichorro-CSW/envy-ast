/* R030 non-compliant: an integer used directly as an if condition. */
static int use(int n);                      //@ R207 R207
static int use(int n)                       //@ R207 R207
{
    int r = 0;                              //@ R207
    if (n)   //@ R030
    {
        r = 1;
    }
    return r;
}
