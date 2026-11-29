/* R028 compliant: a pointer loop counter, initialised, tested and advanced only
   by the for clauses — no counter is a plain integer. */
static int length(const char *s);           //@ R207
static int length(const char *s)            //@ R207
{
    const char *p;
    int         n = 0;                      //@ R207
    for (p = s; *p != '\0'; p++)
    {
        n = n + 1;
    }
    return n;
}
