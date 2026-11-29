/* R022 non-compliant: a _Noreturn function returns to its caller. */
static _Noreturn void quit(void);
static _Noreturn void quit(void)   //@ R022
{
    return;
}
