/* R020 compliant: calling a void function discards nothing. */
static void do_nothing(int x)               //@ R207
{
    (void)x;
}
static int run4(int x);                     //@ R207 R207
static int run4(int x)                      //@ R207 R207
{
    do_nothing(x);
    return x;
}
