/* R003 non-compliant: a backward goto (label declared before the goto). */
static int countdown(int n);                //@ R207 R207
static int countdown(int n)                 //@ R207 R207
{
    int total = 0;                          //@ R207
back:
    total = total + n;
    n = n - 1; //@ R021
    if (n > 0)
    {
        goto back; //@ R002 R003
    }
    return total;
}
