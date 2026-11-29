/* R019 compliant: a larger array satisfies the declared minimum. */
static void fill(int a[10]);
static void run(void);
static void run(void)
{
    int big[20];                            //@ R207
    fill(big);
}
