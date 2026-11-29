/* R013 non-compliant: stacked case labels form a single clause (no default). */
static int stacked(int x);                  //@ R207 R207
static int stacked(int x)                   //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x) //@ R011 R013
    {
        case 1:
        case 2:  r = 1; break;
    }
    return r;
}
