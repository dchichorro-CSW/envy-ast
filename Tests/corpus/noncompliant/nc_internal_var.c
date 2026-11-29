/* R036 non-compliant: 'counter' has internal linkage (from the static
   definition), but this redeclaration omits static and writes extern. */
static int counter = 0;                     //@ R207
extern int counter;   //@ R036 R207

static int read_counter(void);              //@ R207
static int read_counter(void)               //@ R207
{
    return counter;
}
