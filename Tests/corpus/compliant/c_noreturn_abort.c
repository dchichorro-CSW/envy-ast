/* R022 compliant: the _Noreturn function ends the program and never returns. */
static _Noreturn void fatal(void);
static _Noreturn void fatal(void)
{
    __builtin_abort();      //@ R202
}
