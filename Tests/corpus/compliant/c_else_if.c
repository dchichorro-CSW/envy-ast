/*
 * R001 / R007 compliant guard: a terminated else-if chain with braced bodies.
 * The else whose body is another if must NOT be flagged (R001), and the chain
 * ends with a plain else (R007).
 */
static int classify(int x);                 //@ R207 R207
static int classify(int x)                  //@ R207 R207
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
