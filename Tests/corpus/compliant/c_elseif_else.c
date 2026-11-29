/* R007 compliant: the else-if chain is terminated with a final else. */
static int classify3(int x);                //@ R207 R207
static int classify3(int x)                 //@ R207 R207
{
    int r;                                  //@ R207
    if (x < 0)
    {
        r = -1;
    }
    else if (x == 0)
    {
        r = 0;
    }
    else
    {
        r = 1;
    }
    return r;
}
