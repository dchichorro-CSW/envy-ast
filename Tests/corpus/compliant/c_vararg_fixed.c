/* R015 compliant: a fixed-parameter function replaces a variadic one. */
static int max2(int a, int b);              //@ R207 R207 R207
static int max2(int a, int b)               //@ R207 R207 R207
{
    int m = a;                              //@ R207
    if (b > a)
    {
        m = b;
    }
    return m;
}
