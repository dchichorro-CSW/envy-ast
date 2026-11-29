/* R024 non-compliant: every path ends by calling a non-returning primitive. */
static void die(void);
static void die(void)   //@ R024
{
    __builtin_abort();      //@ R202
}
