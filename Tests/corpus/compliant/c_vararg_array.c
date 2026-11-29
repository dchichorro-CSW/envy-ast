/* R015 compliant: variable data passed as an explicit array plus a count. */
static int sum_array(const int *values, int count); //@ R207 R207 R207
static int sum_array(const int *values, int count) //@ R207 R207 R207
{
    int total = 0;                          //@ R207
    int i = 0;                              //@ R207
    while (i < count)
    {
        total = total + values[i];
        i = i + 1;
    }
    return total;
}
