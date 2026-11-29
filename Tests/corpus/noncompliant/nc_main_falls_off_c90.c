//@std c90
/* R018 non-compliant (Rule 17.4): Rule 17.4's exception for main is for C99 and later, where
   reaching the end of main returns zero. Under C90 the value handed to the host is undefined
   as it is for any other function. */
extern void work(void);              //@ R088

int main(void)                       //@ R018
{
    work();
}
