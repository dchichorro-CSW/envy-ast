/* R020 non-compliant: a non-void return value discarded as a comma's left operand. */
static int step(int x);                     //@ R207 R207
static int run(int x);                      //@ R207 R207
static int run(int x)                       //@ R207 R207
{
    int y = (step(x), x);   //@ R020 R045 R207
    return y;
}
