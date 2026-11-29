/* R001 compliant: if and else bodies are brace-enclosed blocks. */
static int check(int x);                    //@ R207 R207
static int check(int x)                     //@ R207 R207
{
    int r = 0;                              //@ R207
    if (x > 0)
    {
        r = 1;
    }
    else
    {
        r = 0;
    }
    return r;
}
