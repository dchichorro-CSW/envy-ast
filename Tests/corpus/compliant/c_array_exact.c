/* R019 compliant: the argument provides exactly the declared number of elements. */
static void fill(int a[10]);
static void run(void);
static void run(void)
{
    int exact[10];                          //@ R207
    fill(exact);
}
