/* R009 non-compliant: a case label is nested inside an inner block. */
static int classify_b(int x);               //@ R207 R207
static int classify_b(int x)                //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        case 0:  r = 1; break;
        {
            case 1:  r = 2; break; //@ R009
        }
        default: r = 9; break;
    }
    return r;
}
