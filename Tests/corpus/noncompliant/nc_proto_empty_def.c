/* R034 non-compliant: a function defined with an empty parameter list is not in
   prototype form; a function that takes no parameters must use '(void)'. */
static int fresh_id();   //@ R034 R207
static int fresh_id()   //@ R034 R207
{
    return 0;
}
