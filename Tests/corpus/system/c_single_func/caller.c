/* Declares helper (defined in lib.c) and calls it — no second definition. */
int helper(int x);   //@ R088 R207 R207

int go(void);   //@ R088 R207

int go(void)                                //@ R207
{
    return helper(1);
}
