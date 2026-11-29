/* R035 non-compliant: an array with external linkage declared without a size. */
extern int lookup[];   //@ R035 R088 R207

static int first(void);                     //@ R207
static int first(void)                      //@ R207
{
    return lookup[0];
}
