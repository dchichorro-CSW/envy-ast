/* R023 non-compliant: _Noreturn function returning a pointer. */
static _Noreturn int* forever(void);   //@ R023 R207
static _Noreturn int* forever(void) //@ R023 R207
{
    for (;;)
    {
    }
}
