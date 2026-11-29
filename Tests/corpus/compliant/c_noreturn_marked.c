/* R024 compliant: a never-returning loop function is declared _Noreturn.
   Uses for(;;) rather than while(1): the latter's '1' is not essentially
   Boolean and would (correctly) trip R030 (14.4). */
static _Noreturn void run_loop(void);
static _Noreturn void run_loop(void)
{
    for (;;)
    {
    }
}
