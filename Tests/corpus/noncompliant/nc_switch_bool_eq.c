/* R014 non-compliant: switch on a comparison (essentially Boolean). */
static int is_zero(int x);                  //@ R207 R207
static int is_zero(int x)                   //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x == 0) //@ R014
    {
        case 0:  r = 10; break;
        default: r = 20; break;
    }
    return r;
}
