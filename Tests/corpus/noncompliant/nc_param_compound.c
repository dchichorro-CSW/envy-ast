/* R021 non-compliant: a parameter is modified with a compound assignment. */
static int scale2(int x);                   //@ R207 R207
static int scale2(int x)                    //@ R207 R207
{
    x += 5; //@ R021
    return x;
}
