/* R019 non-compliant: the array argument is smaller than the parameter declares. */
static void fill(int a[10]);
static void run(void);
static void run(void)
{
    int small[5];                           //@ R207
    fill(small);   //@ R019
}
