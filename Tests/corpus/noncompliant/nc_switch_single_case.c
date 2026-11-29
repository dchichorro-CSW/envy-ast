/* R013 non-compliant: a single-case switch (also missing default). */
static int one_case(int x);                 //@ R207 R207
static int one_case(int x)                  //@ R207 R207
{
    int r = 0;                              //@ R207
    switch (x) //@ R011 R013
    {
        case 5:  r = 1; break;
    }
    return r;
}
