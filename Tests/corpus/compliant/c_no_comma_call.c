/* R045 compliant: commas that separate function arguments are not the comma
   operator. */
static int add3(int a, int b, int c);       //@ R207 R207 R207 R207

static int call_it(void);                   //@ R207
static int call_it(void)                    //@ R207
{
    return add3(1, 2, 3);
}
