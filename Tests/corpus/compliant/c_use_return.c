/* R020 compliant: the non-void result is used. */
static int compute3(int x)                  //@ R207 R207
{
    return x * 2;
}
static int run3(int x);                     //@ R207 R207
static int run3(int x)                      //@ R207 R207
{
    int r = compute3(x);                    //@ R207
    return r;
}
