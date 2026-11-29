/* R021 non-compliant: a parameter is incremented. */
static int bump(int x);                     //@ R207 R207
static int bump(int x)                      //@ R207 R207
{
    x++; //@ R021
    return x;
}
