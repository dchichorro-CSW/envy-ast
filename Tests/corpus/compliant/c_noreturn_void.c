/* R023 compliant: a _Noreturn function correctly returns void. */
static _Noreturn void halt(void);
static _Noreturn void halt(void)
{
    for (;;)
    {
    }
}
