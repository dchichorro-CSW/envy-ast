/* R007 compliant, guard: if/else with no else-if is not a chain. */
static int at_least_zero(int x);            //@ R207 R207
static int at_least_zero(int x)             //@ R207 R207
{
    int r = x;                              //@ R207
    if (x < 0)
    {
        r = 0;
    }
    else
    {
        r = x;
    }
    return r;
}
