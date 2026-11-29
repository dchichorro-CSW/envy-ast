/* R018 compliant: every path returns a value. */
static int doubled(int x);                  //@ R207 R207
static int doubled(int x)                   //@ R207 R207
{
    return x * 2;
}
