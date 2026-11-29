/* R020 compliant: the discarded result is explicitly cast to void. */
static int compute2(int x)                  //@ R207 R207
{
    return x * 2;
}
static int run2(int x);                     //@ R207 R207
static int run2(int x)                      //@ R207 R207
{
    (void)compute2(x);
    return x;
}
