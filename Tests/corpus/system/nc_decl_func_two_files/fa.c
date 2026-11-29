/* R041: worker is declared here and again in fb.c, rather than once in a header. */
int worker(int x);   //@ R041 R088 R207 R207

int ra(void);   //@ R088 R207

int ra(void)                                //@ R207
{
    return worker(1);
}
