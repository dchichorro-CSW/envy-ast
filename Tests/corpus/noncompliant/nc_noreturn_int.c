/* R023 non-compliant: _Noreturn function with a non-void return type. */
static _Noreturn int spin(void);   //@ R023 R207
static _Noreturn int spin(void) //@ R023 R207
{
    for (;;)
    {
    }
}
