/* R024 non-compliant: the function never returns but is not declared _Noreturn. */
static void spin_forever(void);
static void spin_forever(void)   //@ R024
{
    for (;;)
    {
    }
}
