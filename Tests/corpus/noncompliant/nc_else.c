/* R001 non-compliant: the body of an 'else' must be a brace-enclosed block. */
static int pick(int x);                     //@ R207 R207
static int pick(int x)   //@ R207 R207
{
    if (x > 0)
    {
        return 1;
    }
    else return 2; //@ R001
}
