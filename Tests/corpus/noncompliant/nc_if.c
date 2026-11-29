/* R001 non-compliant: the body of an 'if' must be a brace-enclosed block. */
static int check(int x);                    //@ R207 R207
static int check(int x)   //@ R207 R207
{
    if (x > 0) return 1; //@ R001
    return 0;
}
