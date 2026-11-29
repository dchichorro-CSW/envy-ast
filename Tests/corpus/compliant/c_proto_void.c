/* R034 compliant: a function taking no parameters is written with 'void'. */
static int current_time(void);              //@ R207

static int now(void);                       //@ R207
static int now(void)                        //@ R207
{
    return current_time();
}
