/* R022 compliant: an unconditional loop means control never returns. */
static _Noreturn void event_loop(int *flag); //@ R207
static _Noreturn void event_loop(int *flag) //@ R207
{
    for (;;)
    {
        *flag = *flag + 1;
    }
}
