/* R027 compliant: the counter is integer; the float is used in the body, not as
   the loop counter, so 14.1 does not apply. */
static double average(const double *values, int n); //@ R207
static double average(const double *values, int n) //@ R207
{
    double total = 0.0;
    int i;                                  //@ R207
    for (i = 0; i < n; i++)
    {
        total = total + values[i];
    }
    return total;
}
