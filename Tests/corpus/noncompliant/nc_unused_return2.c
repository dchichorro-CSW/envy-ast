/* R020 non-compliant: discarding a non-void call result. */
static int next_id(void)                    //@ R207
{
    return 42;
}
static int process1(void);                  //@ R207
static int process1(void)                   //@ R207
{
    next_id(); //@ R020
    return 0;
}
