/* R021 compliant: the parameter is read-only; a local copy is modified. */
static int doubled(int x);                  //@ R207 R207
static int doubled(int x)                   //@ R207 R207
{
    int r = x;                              //@ R207
    r = r * 2;
    return r;
}
