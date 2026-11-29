/* R012 compliant: default as the first label. */
static int with_default_first(int x);       //@ R207 R207
static int with_default_first(int x)        //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x)
    {
        default: r = 0; break;
        case 1:  r = 1; break;
    }
    return r;
}
