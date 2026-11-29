/* R010 compliant: both arms of the clause's if/else are _Noreturn calls, so the
   clause cannot complete (this is the pattern Lua's ltm.c uses). */
static _Noreturn void panic(void);
static void arbitrate(int x, int *out);     //@ R207 R207
static void arbitrate(int x, int *out)      //@ R207 R207
{
    switch (x)
    {
        case 0:
            if (x > 0)
            {
                panic();
            }
            else
            {
                panic();
            }
        default:
            *out = 0;
            break;
    }
}
