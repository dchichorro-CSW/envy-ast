/* R024 non-compliant: delegates to a _Noreturn function and so never returns. */
static _Noreturn void halt_now(void);
static void give_up(void);
static void give_up(void)   //@ R024
{
    halt_now();
}
