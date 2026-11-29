/* The second external definition of compute — the duplicate 8.6 forbids. */
int compute(void);   //@ R088 R207

int compute(void)                           //@ R207
{
    return 2;
}
