/* R030 compliant: the condition is an explicit comparison. */
static int classify(int n);                 //@ R207 R207
static int classify(int n)                  //@ R207 R207
{
    int r = 0;                              //@ R207
    if (n > 0)
    {
        r = 1;
    }
    return r;
}
