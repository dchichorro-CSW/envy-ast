/* R012 non-compliant: default sits in the middle of three cases. */
static int pick(int x);                     //@ R207 R207
static int pick(int x)                      //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        case 1:  r = 10; break;
        default: r = 99; break; //@ R012
        case 2:  r = 20; break;
    }
    return r;
}
