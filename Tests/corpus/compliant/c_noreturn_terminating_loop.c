/* R024 compliant: the loop can exit, so control returns to the caller. */
static void count_down(int n);              //@ R207
static void count_down(int n)               //@ R207
{
    int i = n;                              //@ R207
    while (i > 0)
    {
        i = i - 1;
    }
}
