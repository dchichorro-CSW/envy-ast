/* R012 non-compliant: default between the first and last case. */
static int route(int x);                    //@ R207 R207
static int route(int x)                     //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        case 1:  r = 1; break;
        case 2:  r = 2; break;
        default: r = 0; break; //@ R012
        case 3:  r = 3; break;
    }
    return r;
}
