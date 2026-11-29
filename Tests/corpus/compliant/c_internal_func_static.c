/* R036 compliant: both the declaration and the definition use static. */
static int helper(void);                    //@ R207

static int helper(void)                     //@ R207
{
    return 1;
}

static int run(void);                       //@ R207
static int run(void)                        //@ R207
{
    return helper();
}
