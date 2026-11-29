/* R014 non-compliant: switch on a logical negation (essentially Boolean). */
static int negate(int x);                   //@ R207 R207
static int negate(int x)                    //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (!x) //@ R014 R096
    {
        case 0:  r = 1; break;
        default: r = 2; break;
    }
    return r;
}
