/* R036 compliant: every declaration of the internal-linkage object uses static. */
static int counter;                         //@ R207
static int counter = 0;                     //@ R207

static int read_counter(void);              //@ R207
static int read_counter(void)               //@ R207
{
    return counter;
}
