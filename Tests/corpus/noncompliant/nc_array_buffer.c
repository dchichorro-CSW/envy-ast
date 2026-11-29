/* R019 non-compliant: a 4-element buffer passed where 32 elements are required. */
static void copy_name(char dest[32]);
static void run(void);
static void run(void)
{
    char buf[4];
    copy_name(buf);   //@ R019
}
