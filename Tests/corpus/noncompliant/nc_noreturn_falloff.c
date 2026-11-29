/* R022 non-compliant: a _Noreturn function reaches the end of its body. */
static _Noreturn void finish(int *p);       //@ R207
static _Noreturn void finish(int *p)   //@ R022 R207
{
    *p = 0;
}
