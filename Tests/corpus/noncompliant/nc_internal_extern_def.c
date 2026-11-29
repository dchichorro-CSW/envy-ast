/* R036 non-compliant: 'compute' has internal linkage (from the static
   declaration), yet its definition is written extern instead of static. */
static int compute(void);                   //@ R207

extern int compute(void)   //@ R036 R207
{
    return 42;
}

static int run(void);                       //@ R207
static int run(void)                        //@ R207
{
    return compute();
}
