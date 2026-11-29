/* R031 compliant: ordinary pointer parameters and locals with no restrict. */
static int sum_array(const int *data, int n); //@ R207 R207 R207
static int sum_array(const int *data, int n) //@ R207 R207 R207
{
    const int *p = data;                    //@ R207
    int        total = 0;                   //@ R207
    int        i;                           //@ R207
    for (i = 0; i < n; i++)
    {
        total = total + p[i];
    }
    return total;
}
