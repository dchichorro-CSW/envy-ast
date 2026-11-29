/* R022 compliant: delegates to another _Noreturn function, so it never returns. */
static _Noreturn void terminate_now(void);
static _Noreturn void shutdown_all(void);
static _Noreturn void shutdown_all(void)
{
    terminate_now();
}
