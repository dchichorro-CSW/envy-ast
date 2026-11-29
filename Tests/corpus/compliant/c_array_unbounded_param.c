/* R019 compliant: a pointer parameter and an unsized array parameter declare no
   bound, so no argument size is required of the caller. */
static void take_ptr(int *a, int n);        //@ R207 R207
static void take_open(int a[]);
static void run(void);
static void run(void)
{
    int small[2];                           //@ R207
    take_ptr(small, 2);
    take_open(small);
}
