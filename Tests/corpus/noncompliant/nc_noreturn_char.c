/* R023 non-compliant: _Noreturn function returning char. */
static _Noreturn char loop_forever(void);   //@ R023
static _Noreturn char loop_forever(void) //@ R023
{
    for (;;)
    {
    }
}
