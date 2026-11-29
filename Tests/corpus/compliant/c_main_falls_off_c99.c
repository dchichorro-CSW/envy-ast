//@std c99
/* R018 compliant (Rule 17.4): from C99 on, reaching the end of main returns zero, and that is
   the rule's exception. */
extern void work(void);              //@ R088

int main(void)
{
    work();
}
