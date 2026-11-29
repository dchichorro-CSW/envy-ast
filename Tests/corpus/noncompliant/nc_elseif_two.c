/* R007 non-compliant: an if / else-if chain with no terminating else. */
static int sign(int x);                     //@ R207 R207
static int sign(int x)                      //@ R207 R207
{
    int r = 0;                              //@ R207
    if (x > 0) //@ R007
    {
        r = 1;
    }
    else if (x < 0)
    {
        r = -1;
    }
    return r;
}
