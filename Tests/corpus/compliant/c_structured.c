/* R002 compliant: structured control flow only, no goto. */
static int first_even(int n);               //@ R207 R207
static int first_even(int n)                //@ R207 R207
{
    int i = 0;                              //@ R207
    int found = -1;                         //@ R207
    for (i = 0; i < n; i = i + 1)
    {
        if ((i % 2) != 0)
        {
            continue;
        }
        found = i;
        break;
    }
    return found;
}
