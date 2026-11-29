/* R040: compute is defined here and again in b_impl.c. */
int compute(void);   //@ R088 R207

int compute(void)   //@ R040 R207
{
    return 1;
}
