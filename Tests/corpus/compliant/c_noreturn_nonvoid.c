/* R024 compliant: a non-void function that never returns is NOT told to be
   _Noreturn -- that requires a void return type (R023), so the advice would be
   contradictory. (This is the Lua lua_error pattern; the helper is not called 'raise',
   which Rule 5.10 reserves as a file-scope library identifier.) R024 stays silent here. */
static _Noreturn void abandon(void);
static int fail_code(void);                 //@ R207
static int fail_code(void)                  //@ R207
{
    abandon();
}
