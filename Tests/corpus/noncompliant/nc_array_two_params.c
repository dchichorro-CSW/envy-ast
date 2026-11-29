/* R019 non-compliant: the first argument fits, the second is too small. */
static void combine(int a[4], int b[8]);
static void run(void);
static void run(void)
{
    int ok[4];                              //@ R207
    int bad[2];                             //@ R207
    combine(ok, bad);   //@ R019
}
