/* R020 non-compliant: the return value of a non-void call is discarded. */
static int compute1(int x)                  //@ R207 R207
{
    return x * 2;
}
static int run1(int x);                     //@ R207 R207
static int run1(int x)                      //@ R207 R207
{
    compute1(x); //@ R020
    return x;
}
