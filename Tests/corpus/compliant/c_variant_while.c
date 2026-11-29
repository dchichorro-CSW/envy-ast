/* R029 compliant: a loop whose condition varies at run time. */
static int count_up(int limit);             //@ R207 R207
static int count_up(int limit)              //@ R207 R207
{
    int i = 0;                              //@ R207
    while (i < limit)
    {
        i = i + 1;
    }
    return i;
}
