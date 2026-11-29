/* R020 non-compliant: a computed non-void result is thrown away. */
static int add2(int a, int b)               //@ R207 R207 R207
{
    return a + b;
}
static int total1(int x);                   //@ R207 R207
static int total1(int x)                    //@ R207 R207
{
    add2(x, 1); //@ R020
    return x;
}
